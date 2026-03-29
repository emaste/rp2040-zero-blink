/**
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

// Stripped-down version of pico-examples/pio/ws2812 for the single
// WS2812 on the RP2040-Zero.

#include <stdio.h>
#include <stdlib.h>

#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "ws2812.pio.h"

#define NUM_PIXELS 1
#define WS2812_PIN 16

// Check the pin is compatible with the platform
#if WS2812_PIN >= NUM_BANK0_GPIOS
#error Attempting to use a pin>=32 on a platform that does not support it
#endif

#define urgb_u32(r, g, b) \
    ((uint32_t)(r) << 8 | (uint32_t)(g) << 16 | (uint32_t)(b))

int main() {
    //set_sys_clock_48();

    // todo get free sm
    PIO pio;
    uint sm;
    uint offset;

    // This will find a free pio and state machine for our program and load it for us
    // We use pio_claim_free_sm_and_add_program_for_gpio_range (for_gpio_range variant)
    // so we will get a PIO instance suitable for addressing gpios >= 32 if needed and supported by the hardware
    bool success = pio_claim_free_sm_and_add_program_for_gpio_range(&ws2812_program, &pio, &sm, &offset, WS2812_PIN, 1, true);
    hard_assert(success);

    ws2812_program_init(pio, sm, offset, WS2812_PIN, 800000, /* RGBW */ false);

    // Start with all LEDs fully on.
    pio_sm_put_blocking(pio, sm, urgb_u32(0xff, 0xff, 0xff) << 8u);
    sleep_ms(1000);
    pio_sm_put_blocking(pio, sm, 0 << 8u);
    sleep_ms(500);

    // Cycle through the rainbow.
    uint32_t colours[] = {
        urgb_u32(0xff, 0x00, 0x00), // Red
        urgb_u32(0xff, 0x1f, 0x00), // Orange
        urgb_u32(0xff, 0x4f, 0x00), // Yellow
        urgb_u32(0x00, 0xff, 0x00), // Green
        urgb_u32(0x00, 0x00, 0xff), // Blue
        urgb_u32(0x4b, 0x00, 0x82), // Indigo
    };
    int i = 0;
    while (true) {
        pio_sm_put_blocking(pio, sm, colours[i++] << 8u);
        i %= count_of(colours);
        sleep_ms(500);

        pio_sm_put_blocking(pio, sm, 0 << 8u);
        sleep_ms(500);
    }
}
