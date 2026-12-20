// Test des Vorladens ohne Browser oder echte Mediendateien.
const fs = require('node:fs');
const vm = require('node:vm');
const assert = require('node:assert/strict');
const script = fs.readFileSync(__dirname + '/../dashboard/static/app.js', 'utf8');
async function run(count) {
    const ids = [];
    const scope = {
        performance, window: {location:{protocol:'http:', host:'localhost'}},
        document: {getElementById: () => ({}), addEventListener: () => {}},
        collect: (id) => ids.push(id),
        fetch: async (url) => {
            assert.equal(url, '/status');
            return {ok:true, json:async () => ({num_media:count})};
        },
    };
    await vm.runInNewContext(script + `
        log = () => {};
        updateWaitingText = () => {};
        preloadMediaPair = async id => collect(id);
        preloadAllMedia()
    `, scope);
    assert.deepEqual(ids.sort((a,b)=>a-b), Array.from({length:count},(_,i)=>i+1));
}
(async () => {
    for(let n=1;n<=10;n++) await run(n*10);
    console.log("Dashboard /status + preload IDs 10..100 OK (mock data)");
})().catch(err => {console.error(err);process.exit(1);});
