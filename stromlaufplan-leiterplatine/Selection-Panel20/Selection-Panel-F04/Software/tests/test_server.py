"""Simulierter USB-Port auf Linux, Testserver mit synthetischen Medienangaben."""
import os,pty,sys,asyncio,logging,contextlib,shutil,tempfile,subprocess
from pathlib import Path
from aiohttp.test_utils import TestClient,TestServer
async def run(root):
    sys.path.insert(0,str(root/'server'))
    import server as s
    assert s.NUM_MEDIA == 100
    master,slave=pty.openpty()
    s.SERIAL_PORT=os.ttyname(slave)
    s.state.media_valid={i:{'jpg': True,'mp3':True} for i in range(1,101)}
    os.set_blocking(master,False)
    async with TestClient(TestServer(s.create_app())) as client:
        task=asyncio.create_task(s.serial_reader_task())
        for _ in range(150):
            if s.state.serial_connected: break
            await asyncio.sleep(.01)
        assert s.state.serial_connected
        for path in ('/','/static/app.js','/static/styles.css'):
            assert (await client.get(path)).status==200
        assert (await (await client.get('/status')).json())['num_media']==100
        assert (await client.get('/test/play/101')).status==400
        w=await client.ws_connect('/ws')
        os.write(master,b'READY\nFW selection-panel v2.5.1-M\n')
        for i in range(1,101):
            os.write(master,f"PRESS {i:03d}\n".encode())
            assert await w.receive_json(timeout=1)=={'type':'stop'}
            assert await w.receive_json(timeout=1)=={'type':'play','id':i}
        await w.send_json({'type':'ended','id':99})
        await asyncio.sleep(.04)
        assert s.state.current_id==100
        await w.send_json({'type':'ended','id':100})
        await asyncio.sleep(.08)
        assert os.read(master,1024)==b'LEDCLR\n' and s.state.current_id is None
        print("Linux PTY + HTTP + WebSocket: 001..100 OK, 101 rejected, stale ended 099 ignored, LEDCLR on 100 OK")
        await w.close()
        task.cancel()
        with contextlib.suppress(asyncio.CancelledError):await task
        os.close(slave);os.close(master)
if __name__=='__main__':
    logging.basicConfig(level=logging.CRITICAL)
    with tempfile.TemporaryDirectory() as d:
        src=Path(__file__).resolve().parents[1]
        root=Path(d)/'app'
        shutil.copytree(src,root,ignore=shutil.ignore_patterns('media','.pio','.git','__pycache__'))
        for i in (0,1,2,9,10,11):
            a=subprocess.run([sys.executable,str(root/'module.py'),str(i)],capture_output=True)
            assert (a.returncode==0)==(1<=i<=10)
        asyncio.run(run(root))
