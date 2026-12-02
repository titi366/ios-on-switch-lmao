// TegraPanelId.h and TegraLcdPanel.h on the host: hekate's panel IDs map to the panels the display drivers bring up, and
// every DSI packet of the LCD tables is well formed.
#include <gtest/gtest.h>

#include <cstdint>
#include <initializer_list>

#include "../TegraLcdPanel.h"
#include "../TegraPanelId.h"

using namespace tegra_panel_id;
using tegra_lcd_panel::Packet;

TEST(TegraPanelId, HekateIdsMapToTheirPanels)
{
    EXPECT_EQ(kindOf(0x2050), Kind::kOled);
    EXPECT_EQ(kindOf(0x0F20), Kind::kInl62);
    EXPECT_EQ(kindOf(0x0F30), Kind::kAuo62);
    EXPECT_EQ(kindOf(0x1020), Kind::kInl55);
    EXPECT_EQ(kindOf(0x1030), Kind::kAuo55);
    EXPECT_EQ(kindOf(0x1040), Kind::kSharp55);
    EXPECT_EQ(kindOf(0xCCCC), Kind::kUnknown);
}

TEST(TegraPanelId, EveryJdiRevisionIsOnePanel)
{
    for (uint32_t id : {0x0010u, 0x0910u, 0x2610u, 0x3A10u, 0xFF10u})
        EXPECT_EQ(kindOf(id), Kind::kJdi62) << std::hex << id;
}

TEST(TegraPanelId, OnlyThePanelsWithAColdInitAreSupported)
{
    for (Kind kind : {Kind::kOled, Kind::kJdi62, Kind::kInl62, Kind::kAuo62})
        EXPECT_TRUE(isSupported(kind));
    for (Kind kind : {Kind::kUnknown, Kind::kInl55, Kind::kAuo55, Kind::kSharp55})
        EXPECT_FALSE(isSupported(kind));
}

TEST(TegraPanelId, OnlyTheOledAndTheUnknownAreNotLcds)
{
    EXPECT_FALSE(isLcd(Kind::kOled));
    EXPECT_FALSE(isLcd(Kind::kUnknown));
    for (Kind kind : {Kind::kJdi62, Kind::kInl62, Kind::kAuo62, Kind::kInl55, Kind::kAuo55, Kind::kSharp55})
        EXPECT_TRUE(isLcd(kind));
}

namespace {
constexpr uint32_t kDcsLongWrite = 0x39, kDcsShortWrite = 0x05, kDcsShortWriteParam = 0x15;

// A long write's header carries its payload byte count in bits 23:8, and the words after it hold exactly that many bytes
// rounded up; a short write is its header word alone.
void expectWellFormed(const Packet &packet)
{
    ASSERT_GE(packet.count, 1u);
    const uint32_t header = packet.words[0];
    switch (header & 0xFF) {
    case kDcsLongWrite:
        EXPECT_EQ(packet.count - 1, (((header >> 8) & 0xFFFF) + 3) / 4) << std::hex << header;
        break;
    case kDcsShortWrite:
    case kDcsShortWriteParam:
        EXPECT_EQ(packet.count, 1u) << std::hex << header;
        break;
    default:
        ADD_FAILURE() << "unknown DSI data type in header " << std::hex << header;
    }
}

template <size_t N> void expectAllWellFormed(const Packet (&packets)[N])
{
    for (const Packet &packet : packets)
        expectWellFormed(packet);
}
}  // namespace

TEST(TegraLcdPanel, EveryPacketIsWellFormed)
{
    expectAllWellFormed(tegra_lcd_panel::kJdiInit);
    expectAllWellFormed(tegra_lcd_panel::kJdiDeinit);
    expectAllWellFormed(tegra_lcd_panel::kAuoDeinit);
    expectWellFormed(tegra_lcd_panel::packet(tegra_lcd_panel::kExtcUnlock));
    expectWellFormed(tegra_lcd_panel::packet(tegra_lcd_panel::kPowerControlInl));
    expectWellFormed(tegra_lcd_panel::packet(tegra_lcd_panel::kPowerControlAuo));
}

TEST(TegraLcdPanel, TheInlAndAuoPowerControlsDifferOnlyInTheirFirstWord)
{
    using namespace tegra_lcd_panel;
    EXPECT_EQ(kPowerControlInl[0], kPowerControlAuo[0]);
    EXPECT_NE(kPowerControlInl[1], kPowerControlAuo[1]);
    EXPECT_EQ(kPowerControlInl[2], kPowerControlAuo[2]);
}
