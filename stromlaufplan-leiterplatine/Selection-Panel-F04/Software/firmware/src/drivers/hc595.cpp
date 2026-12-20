/**
 * @file hc595.cpp
 * @brief 74HC595 Implementation
 */

// =============================================================================
// INCLUDES
// =============================================================================

#include "drivers/hc595.h"

// =============================================================================
// OEFFENTLICHE FUNKTIONEN
// =============================================================================

void Hc595::init(SpiBus &bus) {
    // R21 haelt /OE beim Start auf HIGH. Vor der ersten Freigabe
    // alle Module mit Null laden und den Speicher uebernehmen.
    pinMode(PIN_LED_OE, OUTPUT);
    digitalWrite(PIN_LED_OE, HIGH);

    // Latch-Pin (RCK/STCP): Steigende Flanke uebernimmt Daten
    pinMode(PIN_LED_RCK, OUTPUT);
    digitalWrite(PIN_LED_RCK, LOW);

    uint8_t off[LED_BYTES] = {};
    write(bus, off);

    // Output Enable (OE): Active-Low
    if (USE_OE_PWM) {
        // PWM fuer stufenlose Helligkeitsregelung
        ledcSetup(LEDC_CHANNEL, PWM_FREQ_HZ, LEDC_RESOLUTION);
        ledcAttachPin(PIN_LED_OE, LEDC_CHANNEL);
        setBrightness(PWM_DUTY_PERCENT);
    } else {
        // Ohne PWM: OE dauerhaft aktiv (LOW)
        digitalWrite(PIN_LED_OE, LOW);
    }
}

void Hc595::setBrightness(uint8_t percent) {
    if (!USE_OE_PWM) {
        return;
    }

    // OE ist active-low: 100% Helligkeit = 0% PWM-Duty
    // percent=100 -> duty=0   -> OE dauerhaft LOW -> volle Helligkeit
    // percent=0   -> duty=255 -> OE dauerhaft HIGH -> aus
    const uint32_t max_duty = (1u << LEDC_RESOLUTION) - 1;
    const uint32_t duty = max_duty - (percent * max_duty / 100);
    ledcWrite(LEDC_CHANNEL, duty);
}

void Hc595::write(SpiBus &bus, uint8_t *state) {
    maskUnused(state);

    {
        SpiGuard guard(bus, _spi);

        // Daisy-Chain: Letztes Byte zuerst senden
        // Das ferne Modul bekommt zuerst U2, dann U1.
        // Das zuletzt gesendete Byte bleibt im ersten IC (IC0 = LED 1-8)
        for (int i = LED_BYTES - 1; i >= 0; --i) {
            SPI.transfer(state[i]);
        }
    }

    latch();
}

// =============================================================================
// PRIVATE METHODEN
// =============================================================================

void Hc595::maskUnused(uint8_t *state) {
    // U2 je Modul nutzt nur QA und QB.
    for (size_t i = 1; i < LED_BYTES; i += 2) {
        state[i] &= 0x03u;
    }
}

void Hc595::latch() {
    // Steigende Flanke an RCK uebernimmt Schieberegister -> Ausgaenge
    // Alle ICs in der Kette latchen synchron
    digitalWrite(PIN_LED_RCK, HIGH);
    delayMicroseconds(1); // Setup-Zeit (Datenblatt: 20 ns)
    digitalWrite(PIN_LED_RCK, LOW);
}
