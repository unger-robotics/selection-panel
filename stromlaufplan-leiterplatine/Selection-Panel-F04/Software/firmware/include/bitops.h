#ifndef BITOPS_H
#define BITOPS_H

#include "config.h"
#include <Arduino.h>

// Rev. 1.4-M. IDs 1..10 pro Modul, 16 physische Bits.
// Byte 0 enthaelt die ersten acht Kanaele, Byte 1 die letzten zwei.
// Nur fuer gueltige IDs 1..BTN_COUNT aufrufen.
static inline uint8_t module_slot(uint8_t id) {
    return static_cast<uint8_t>(((id - 1) / 10) * 16 + (id - 1) % 10);
}
static inline uint8_t btn_byte(uint8_t id) { return module_slot(id) / 8; }
static inline uint8_t btn_bit(uint8_t id) { return 7 - (module_slot(id) % 8); }
static inline uint8_t led_byte(uint8_t id) { return module_slot(id) / 8; }
static inline uint8_t led_bit(uint8_t id) { return module_slot(id) % 8; }

// ACTIVE-LOW HILFSFUNKTIONEN (fuer Taster)
// =============================================================================
// Taster sind Active-Low: 0 = gedrueckt, 1 = losgelassen

/**
 * @brief Prueft ob Taster gedrueckt ist (Active-Low)
 * @param arr Taster-Array
 * @param id Taster-ID (1-basiert)
 * @return true wenn gedrueckt
 */
static inline bool activeLow_pressed(const uint8_t *arr, uint8_t id) {
    const uint8_t byte_idx = btn_byte(id);
    const uint8_t bit_pos = btn_bit(id);
    return !(arr[byte_idx] & (1u << bit_pos));
}

/**
 * @brief Setzt Taster-Zustand (Active-Low)
 * @param arr Taster-Array
 * @param id Taster-ID (1-basiert)
 * @param pressed true = gedrueckt
 */
static inline void activeLow_setPressed(uint8_t *arr, uint8_t id,
                                        bool pressed) {
    const uint8_t byte_idx = btn_byte(id);
    const uint8_t bit_pos = btn_bit(id);
    if (pressed) {
        arr[byte_idx] &= ~(1u << bit_pos);
    } else {
        arr[byte_idx] |= (1u << bit_pos);
    }
}

// =============================================================================
// LED HILFSFUNKTIONEN
// =============================================================================

/**
 * @brief Prueft ob LED eingeschaltet ist
 * @param arr LED-Array
 * @param id LED-ID (1-basiert)
 * @return true wenn eingeschaltet
 */
static inline bool led_on(const uint8_t *arr, uint8_t id) {
    const uint8_t byte_idx = led_byte(id);
    const uint8_t bit_pos = led_bit(id);
    return (arr[byte_idx] >> bit_pos) & 1u;
}

/**
 * @brief Setzt LED-Zustand
 * @param arr LED-Array
 * @param id LED-ID (1-basiert)
 * @param on true = einschalten
 */
static inline void led_set(uint8_t *arr, uint8_t id, bool on) {
    const uint8_t byte_idx = led_byte(id);
    const uint8_t bit_pos = led_bit(id);
    if (on) {
        arr[byte_idx] |= (1u << bit_pos);
    } else {
        arr[byte_idx] &= ~(1u << bit_pos);
    }
}

#endif // BITOPS_H
