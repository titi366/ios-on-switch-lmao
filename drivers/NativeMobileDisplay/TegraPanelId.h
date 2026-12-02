// SPDX-License-Identifier: BSD-2-Clause-Patent
// The Switch panels by hekate's decoded panel ID (bdk/display/di.h PANEL_*, left by its L4T launcher in PMC SECURE_SCRATCH113
// bits 15:0), and which of them the display drivers bring up.
#pragma once

#include <stdint.h>

namespace tegra_panel_id {
enum class Kind : uint8_t { kUnknown, kOled, kJdi62, kInl62, kAuo62, kInl55, kAuo55, kSharp55 };

constexpr uint32_t kJdiLowByte = 0x10;
constexpr uint32_t kInlP062 = 0x0F20, kAuoA062 = 0x0F30, kInl2J055 = 0x1020, kAuoA055 = 0x1030, kShpLq055 = 0x1040;
constexpr uint32_t kSamAms699 = 0x2050;

constexpr Kind kindOf(uint32_t id)
{
    id &= 0xFFFF;
    if ((id & 0xFF) == kJdiLowByte)
        return Kind::kJdi62;
    switch (id) {
    case kInlP062:
        return Kind::kInl62;
    case kAuoA062:
        return Kind::kAuo62;
    case kInl2J055:
        return Kind::kInl55;
    case kAuoA055:
        return Kind::kAuo55;
    case kShpLq055:
        return Kind::kSharp55;
    case kSamAms699:
        return Kind::kOled;
    default:
        return Kind::kUnknown;
    }
}

constexpr bool isLcd(Kind kind)
{
    return kind != Kind::kUnknown && kind != Kind::kOled;
}

constexpr bool isSupported(Kind kind)
{
    return kind == Kind::kOled || kind == Kind::kJdi62 || kind == Kind::kInl62 || kind == Kind::kAuo62;
}
}  // namespace tegra_panel_id
