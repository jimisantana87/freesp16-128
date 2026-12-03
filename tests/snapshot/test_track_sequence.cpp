// SEQUENCE against v1's frame (tests/snapshot/v1/track_sequence.dl): track 1, an empty 16-step pattern (no "sequence"
// view: the screen's empty state), BAR1 shown, TRIGGER TYPE FULL focused, the SEQUENCE strip. With 128-step patterns
// the BAR control has eight segments (1–8) where v1 had BAR1–BAR4: the frame is v1's pixel for pixel outside it.
#include "snapshot/Screens.h"

TEST_CASE("snapshot.track_sequence: SEQUENCE is v1's frame pixel for pixel (but the 8-bar BAR control)", "[snapshot]")
{
    snapshot::ShellFixture fx;
    REQUIRE(fx.shell->open("track.sequence"));
    const auto d = fx.against("track_sequence");
    INFO("differing " << d.differing << " in [" << d.x0 << "," << d.y0 << " – " << d.x1 << "," << d.y1 << "]");
    // The BAR control: x 504–992, the button row y 536–624 (SequenceScreen.cpp kBar).
    CHECK((d.same() || (d.x0 >= 504 && d.x1 < 992 && d.y0 >= 520 && d.y1 < 624)));
}
