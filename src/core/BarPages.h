// The four BAR keys over patterns of up to eight bars: two pages, bars 1–4 and bars 5–8. A BAR key picks its bar on
// the page shown; pressing the lit key again turns the page (BAR 1 shows bar 5, again bar 1). Patterns of four bars
// or fewer have one page and the keys work as on the stock firmware.
#pragma once

#include "core/Limits.h"

#include <algorithm>

namespace core
{
// The bar (1-based) BAR key `key` (1–4) shows, with `shown` (1-based) on screen and `bars` in the pattern.
constexpr int pagedBar(int key, int shown, int bars) noexcept
{
    if (key < 1 || key > kBarKeys)
        return std::clamp(shown, 1, std::max(bars, 1));
    const int upper = key + kBarKeys;
    if (bars <= kBarKeys || upper > bars)
        return std::min(key, std::max(bars, 1));
    if (shown == key)
        return upper; // the lit key again: the other page
    if (shown == upper)
        return key;
    return shown > kBarKeys ? upper : key; // stay on the page shown
}
// The BAR key (1–4) of a bar (1-based), and whether the bar is on the second page.
constexpr int barKeyOf(int bar) noexcept { return (bar - 1) % kBarKeys + 1; }
constexpr bool secondPage(int bar) noexcept { return bar > kBarKeys; }
} // namespace core
