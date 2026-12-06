// The instrument's fixed dimensions. These are the only literal counts the code base may use (lint-specifics flags
// a bare 16 or 6 used as a track/scene/knob count elsewhere). Manual references: A = v1.60 addendum, BM = v1.00.
#pragma once

#include <cstddef>

namespace core
{
inline constexpr int kScenes = 16;            // BM: 16 scenes per project
inline constexpr int kTracks = 16;            // BM: 16 tracks per scene
inline constexpr int kPatterns = 16;          // A: 16 patterns per scene (stock files store 4 PatternData nodes)
inline constexpr int kStepsPerPattern = 128;  // up to 128 steps (8 bars); the stock firmware stops at 64 (BM)
inline constexpr int kStockStepsPerPattern = 64; // BM: the stock's patterns, and its files, hold up to 64 steps
inline constexpr int kStepsPerBar = 16;       // one bar: the 16 step keys (4 beats of 4 steps)
inline constexpr int kBarsPerPattern = kStepsPerPattern / kStepsPerBar; // 8; the 4 BAR keys show them in two pages
inline constexpr int kMaxSlices = 64;          // SLC-001: up to 64 slices (as many as the stock's steps)
inline constexpr int kBarKeys = 4;            // the BAR 1-4 keys
inline constexpr int kMinPatternSteps = 4;    // A p.83: minimum pattern length 4 steps
inline constexpr int kKnobs = 6;              // the six parameter encoders under the screen
inline constexpr int kInsertsPerTrack = 2;    // FX1, FX2
inline constexpr int kPads = 16;
inline constexpr int kMidiChannels = 16;
inline constexpr int kMidiNotesPerStep = 4;   // NOTE + NOTE2..4
inline constexpr int kArrangerRows = 999;     // A: arranger rows

inline constexpr double kEngineRate = 44100.0; // the engine's only sample rate (the codec domain)
inline constexpr int kBlockFrames = 64;        // the engine's fixed block (the stock firmware also renders 64)
inline constexpr int kMaxDevicePeriod = 2048;  // frames
inline constexpr int kPpqn = 24;               // MIDI clock ticks per quarter note
} // namespace core
