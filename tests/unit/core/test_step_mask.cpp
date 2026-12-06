// 128-step patterns: core::StepMask (128 bits in two words) and the BAR keys' two pages (core/BarPages.h).
#include "core/BarPages.h"
#include "core/StepMask.h"

#include <catch_amalgamated.hpp>

#include <vector>

using core::StepMask;

TEST_CASE("core: StepMask holds every step of a 128-step pattern", "[core][steps]")
{
    STATIC_REQUIRE(core::kStepsPerPattern == 128);
    STATIC_REQUIRE(core::kBarsPerPattern == 8);
    StepMask m;
    CHECK(m.none());
    m.set(0);
    m.set(63);
    m.set(64);
    m.set(127);
    m.set(128); // out of range: ignored
    m.set(-1);
    CHECK(m.count() == 4);
    CHECK(m.test(63));
    CHECK(m.test(64));
    CHECK(m.test(127));
    CHECK_FALSE(m.test(128));
    std::vector<int> seen;
    m.forEach([&](int s) { seen.push_back(s); });
    CHECK(seen == std::vector<int> {0, 63, 64, 127});
    m.reset(64);
    m.flip(100);
    CHECK_FALSE(m.test(64));
    CHECK(m.test(100));
}

TEST_CASE("core: StepMask bars and prefixes cross the 64-step word", "[core][steps]")
{
    const auto bar5 = StepMask::bar(64, 0x8001u); // bar 5: steps 65 and 80 (1-based)
    CHECK(bar5.test(64));
    CHECK(bar5.test(79));
    CHECK(bar5.bits16(64) == 0x8001u);
    CHECK(bar5.bits16(48) == 0); // bar 4
    const auto straddle = StepMask::bar(56, 0xFFFFu); // steps 56–71 straddle the words
    CHECK(straddle.count() == 16);
    CHECK(straddle.bits16(56) == 0xFFFFu);
    CHECK(StepMask::first(0).none());
    CHECK(StepMask::first(64).count() == 64);
    CHECK(StepMask::first(100).count() == 100);
    CHECK(StepMask::first(128).count() == 128);
    CHECK(StepMask::first(200).count() == 128);
    CHECK((straddle & StepMask::first(64)).count() == 8);
}

TEST_CASE("core: four BAR keys page through eight bars", "[core][steps]")
{
    using core::pagedBar;
    // Four bars or fewer: the keys work as on the stock.
    CHECK(pagedBar(3, 1, 4) == 3);
    CHECK(pagedBar(3, 3, 4) == 3);
    CHECK(pagedBar(4, 1, 2) == 2); // past the length: the last bar
    // Eight bars: a key picks its bar on the page shown, the lit key again turns the page.
    CHECK(pagedBar(2, 1, 8) == 2);
    CHECK(pagedBar(2, 2, 8) == 6);
    CHECK(pagedBar(2, 6, 8) == 2);
    CHECK(pagedBar(3, 6, 8) == 7); // second page shown: stays there
    CHECK(pagedBar(1, 7, 8) == 5);
    // Six bars: bars 7 and 8 do not exist, so keys 3 and 4 stay on the first page.
    CHECK(pagedBar(2, 2, 6) == 6);
    CHECK(pagedBar(3, 5, 6) == 3);
    CHECK(pagedBar(3, 3, 6) == 3);
    // Pattern length mode uses the same rule: the bar count shown, eight possible.
    CHECK(pagedBar(4, 4, 8) == 8);
    CHECK(pagedBar(4, 8, 8) == 4);
    CHECK(core::barKeyOf(5) == 1);
    CHECK(core::barKeyOf(8) == 4);
    CHECK(core::secondPage(5));
    CHECK_FALSE(core::secondPage(4));
}
