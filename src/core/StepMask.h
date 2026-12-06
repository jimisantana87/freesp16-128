// StepMask: a set of pattern steps, bit s = step s (0-based), kStepsPerPattern bits in 64-bit words. A pattern holds
// up to 128 steps, more than one std::uint64_t (and the unit has no 128-bit integer), so the step masks of the model,
// the engine and the screens use this. Fixed size, no allocation: real-time safe.
#pragma once

#include "core/Limits.h"

#include <array>
#include <bit>
#include <cstdint>

namespace core
{
class StepMask
{
public:
    static constexpr int kBits = kStepsPerPattern;
    static constexpr int kWords = (kBits + 63) / 64;

    constexpr StepMask() noexcept = default;

    static constexpr StepMask of(int step) noexcept
    {
        StepMask m;
        m.set(step);
        return m;
    }
    // Steps 0 … n − 1.
    static constexpr StepMask first(int n) noexcept
    {
        StepMask m;
        for (int w = 0; w < kWords; ++w)
        {
            const int left = n - w * 64;
            m.w_[static_cast<std::size_t>(w)] = left >= 64 ? ~std::uint64_t {0}
                                               : left <= 0 ? 0
                                                           : (std::uint64_t {1} << left) - 1;
        }
        return m;
    }
    // A bar's 16 bits (bit n = step first + n) placed at step `first`.
    static constexpr StepMask bar(int first, std::uint32_t bits16) noexcept
    {
        StepMask m;
        for (int n = 0; n < kStepsPerBar; ++n)
            if ((bits16 >> n & 1u) != 0)
                m.set(first + n);
        return m;
    }

    constexpr void set(int s) noexcept
    {
        if (s >= 0 && s < kBits)
            w_[static_cast<std::size_t>(s >> 6)] |= std::uint64_t {1} << (s & 63);
    }
    constexpr void reset(int s) noexcept
    {
        if (s >= 0 && s < kBits)
            w_[static_cast<std::size_t>(s >> 6)] &= ~(std::uint64_t {1} << (s & 63));
    }
    constexpr void flip(int s) noexcept
    {
        if (s >= 0 && s < kBits)
            w_[static_cast<std::size_t>(s >> 6)] ^= std::uint64_t {1} << (s & 63);
    }
    constexpr bool test(int s) const noexcept
    {
        return s >= 0 && s < kBits && (w_[static_cast<std::size_t>(s >> 6)] >> (s & 63) & 1u) != 0;
    }
    constexpr bool any() const noexcept
    {
        for (auto w : w_)
            if (w != 0)
                return true;
        return false;
    }
    constexpr bool none() const noexcept { return ! any(); }
    constexpr int count() const noexcept
    {
        int n = 0;
        for (auto w : w_)
            n += std::popcount(w);
        return n;
    }
    // The 16 bits of steps first … first + 15 (bit n = step first + n).
    constexpr std::uint16_t bits16(int first) const noexcept
    {
        std::uint16_t out = 0;
        for (int n = 0; n < kStepsPerBar; ++n)
            if (test(first + n))
                out = static_cast<std::uint16_t>(out | (1u << n));
        return out;
    }
    constexpr std::uint64_t word(int i) const noexcept { return w_[static_cast<std::size_t>(i)]; }
    constexpr void setWord(int i, std::uint64_t v) noexcept { w_[static_cast<std::size_t>(i)] = v; }

    // Calls f(step) for every set step, in order.
    template <typename F>
    constexpr void forEach(F&& f) const
    {
        for (int w = 0; w < kWords; ++w)
            for (std::uint64_t m = w_[static_cast<std::size_t>(w)]; m != 0; m &= m - 1)
                f(w * 64 + std::countr_zero(m));
    }

    constexpr StepMask& operator|= (const StepMask& o) noexcept
    {
        for (int w = 0; w < kWords; ++w)
            w_[static_cast<std::size_t>(w)] |= o.w_[static_cast<std::size_t>(w)];
        return *this;
    }
    constexpr StepMask& operator&= (const StepMask& o) noexcept
    {
        for (int w = 0; w < kWords; ++w)
            w_[static_cast<std::size_t>(w)] &= o.w_[static_cast<std::size_t>(w)];
        return *this;
    }
    friend constexpr StepMask operator| (StepMask a, const StepMask& b) noexcept { return a |= b; }
    friend constexpr StepMask operator& (StepMask a, const StepMask& b) noexcept { return a &= b; }
    friend constexpr bool operator== (const StepMask&, const StepMask&) = default;

private:
    std::array<std::uint64_t, kWords> w_ {};
};
} // namespace core
