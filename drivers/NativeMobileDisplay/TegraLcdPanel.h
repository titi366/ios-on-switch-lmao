// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2018 naehrwert
// Copyright (c) 2018-2025 CTCaer
// The 6.2" LCD panels' DSI command packets, taken from hekate (github.com/CTCaer/hekate, GPL-2.0-only): bdk/display/di.inl
// _di_dsi_panel_init_config_jdi, _di_dsi_panel_deinit_config_jdi and _di_dsi_panel_deinit_config_auo, and the INL and AUO
// power control words of bdk/display/di.c display_init. A packet is its words as DSI_WR_DATA takes them, sent with one host
// trigger.
#pragma once

#include <stddef.h>
#include <stdint.h>

namespace tegra_lcd_panel {
struct Packet {
    const uint32_t *words;
    unsigned count;
};

template <size_t N> constexpr Packet packet(const uint32_t (&words)[N])
{
    return {words, static_cast<unsigned>(N)};
}

constexpr uint32_t kExtcUnlock[] = {0x439, 0x9483FFB9};
constexpr uint32_t kPowerControlInl[] = {0x739, 0x751548B1, 0x143209};
constexpr uint32_t kPowerControlAuo[] = {0x739, 0x711148B1, 0x143209};

constexpr uint32_t kJdiInit0[] = {0x0439, 0x9483FFB9};
constexpr uint32_t kJdiInit1[] = {0xBD15};
constexpr uint32_t kJdiInit2[] = {0x1939, 0xAAAAAAD8, 0xAAAAAAEB, 0xAAEBAAAA, 0xAAAAAAAA, 0xAAAAAAEB, 0xAAEBAAAA, 0xAA};
constexpr uint32_t kJdiInit3[] = {0x01BD15};
constexpr uint32_t kJdiInit4[] = {0x2739,     0xFFFFFFD8, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                                  0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFF};
constexpr uint32_t kJdiInit5[] = {0x02BD15};
constexpr uint32_t kJdiInit6[] = {0xF39, 0xFFFFFFD8, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFF};
constexpr uint32_t kJdiInit7[] = {0x00BD15};
constexpr uint32_t kJdiInit8[] = {0x06D915};
constexpr uint32_t kJdiInit9[] = {0x439, 0x000000B9};
constexpr Packet kJdiInit[] = {packet(kJdiInit0), packet(kJdiInit1), packet(kJdiInit2), packet(kJdiInit3),
                               packet(kJdiInit4), packet(kJdiInit5), packet(kJdiInit6), packet(kJdiInit7),
                               packet(kJdiInit8), packet(kJdiInit9)};

constexpr uint32_t kJdiDeinit0[] = {0x439, 0x9483FFB9};
constexpr uint32_t kJdiDeinit1[] = {0x2139,     0x191919D5, 0x19191919, 0x19191919, 0x19191919,
                                    0x19191919, 0x19191919, 0x19191919, 0x19191919, 0x19};
constexpr uint32_t kJdiDeinit2[] = {0xB39, 0x4F0F41B1, 0xF179A433, 0x002D81};
constexpr uint32_t kJdiDeinit3[] = {0x439, 0x000000B9};
constexpr Packet kJdiDeinit[] = {packet(kJdiDeinit0), packet(kJdiDeinit1), packet(kJdiDeinit2), packet(kJdiDeinit3)};

constexpr uint32_t kAuoDeinit0[] = {0x439, 0x9483FFB9};
constexpr uint32_t kAuoDeinit1[] = {0x2C39,     0x191919D5, 0x19191919, 0x19191919, 0x19191919, 0x19191919,
                                    0x19191919, 0x19191919, 0x19191919, 0x19191919, 0x19191919, 0x19191919};
constexpr uint32_t kAuoDeinit2[] = {0x2C39,     0x191919D6, 0x19191919, 0x19191919, 0x19191919, 0x19191919,
                                    0x19191919, 0x19191919, 0x19191919, 0x19191919, 0x19191919, 0x19191919};
constexpr uint32_t kAuoDeinit3[] = {0xB39, 0x711148B1, 0x71143209, 0x114D31};
constexpr uint32_t kAuoDeinit4[] = {0x439, 0x000000B9};
constexpr Packet kAuoDeinit[] = {packet(kAuoDeinit0), packet(kAuoDeinit1), packet(kAuoDeinit2), packet(kAuoDeinit3),
                                 packet(kAuoDeinit4)};
}  // namespace tegra_lcd_panel
