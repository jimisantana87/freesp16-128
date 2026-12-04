// DUCKER's SOURCE (an option Selector with no popup of its own): a tap opens the TRACK 1–16 list over the option's
// parameter, and a choice sets it. Before, the tap asked for a popup named after the key, found none, and did nothing.
#include "deck/boards/sp16/Controls.h"
#include "snapshot/Fixture.h"
#include "snapshot/Snapshot.h"

#include "gui/popups/FxSelectView.h"
#include "gui/screens/effects/FxPluginView.h"
#include "gui/screens/effects/FxView.h"

#include <catch_amalgamated.hpp>

#include <algorithm>
#include <cstdio>
#include <cmath>
#include <deque>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace
{
using hal::Control;
using Kind = hal::ControlEvent::Kind;

// The catalogue's sources (TableSource) plus the Ducker's SOURCE option, an enum TRACK 1–16 (fx/knobs/ducker.cpp).
class DuckerSource final : public gui::ParamSource
{
public:
    const gui::ColumnSpec* spec(std::string_view key) const override
    {
        return key == kKey ? &source_ : table.spec(key);
    }
    float get(std::string_view key, std::uint16_t scope) const override
    {
        if (key != kKey)
            return table.get(key, scope);
        const auto it = set_.find(scope);
        return it == set_.end() ? 0.0f : it->second;
    }
    void set(std::string_view key, std::uint16_t scope, float v) override
    {
        if (key == kKey)
            set_[scope] = v;
        else
            table.set(key, scope, v);
    }
    snapshot::TableSource table;
    static constexpr std::string_view kKey = "fx1.ducker.type1";

private:
    static int formatTrack(const void*, float v, char* buf, int size) noexcept
    {
        return std::snprintf(buf, static_cast<std::size_t>(size), "TRACK %d", static_cast<int>(std::lround(v)) + 1);
    }
    gui::ColumnSpec source_ {.label = "SOURCE", .kind = gui::ColumnSpec::Kind::Enum, .minValue = 0, .maxValue = 15,
                             .format = &formatTrack};
    std::map<std::uint16_t, float> set_;
};

struct Panel
{
    gui::ScreenRegistry screens;
    gui::BodyRegistry bodies;
    gui::PopupRegistry popups;
    DuckerSource values;
    gui::screens::FxSlotsView slots;
    gui::screens::FxPluginView plugin;
    std::map<std::string, const void*, std::less<>> views;
    std::vector<gui::UiCommand> sent;
    std::deque<std::string> sentIds; // the ids of `sent` (string_views into these)
    std::unique_ptr<gui::Shell> shell;
    gui::DrawList dl;
    double now = 10000;

    Panel()
    {
        gui::screens::registerAll(screens, bodies);
        gui::screens::registerPopups(popups);
        auto& s = slots.slots[0];
        s.effect = "ducker";
        s.name = "DUCKER";
        s.visual = "duckEnvelope";
        s.options[0] = {"fx1.ducker.sync", gui::screens::FxOptionView::Control::Toggle, 0};
        s.options[1] = {"fx1.ducker.type1", gui::screens::FxOptionView::Control::Selector, 1};
        slots.changes = 1;
        views["fx.slots"] = &slots;
        views["fx.plugin"] = &plugin;
        gui::ShellConfig cfg;
        cfg.screens = &screens;
        cfg.bodies = &bodies;
        cfg.popups = &popups;
        cfg.values = &values;
        cfg.measure = &snapshot::measure;
        cfg.commands = [this](const gui::UiCommand& c)
        {
            sentIds.emplace_back(c.id);
            sent.push_back(c);
            sent.back().id = sentIds.back();
            return true;
        };
        cfg.views = [this](std::string_view n) -> const void*
        {
            const auto it = views.find(n);
            return it == views.end() ? nullptr : it->second;
        };
        shell = std::make_unique<gui::Shell>(std::move(cfg));
        snapshot::homeTracks(shell->state());
        settle();
    }
    ~Panel() { shell.reset(); }
    Panel(const Panel&) = delete;
    Panel& operator=(const Panel&) = delete;

    void settle()
    {
        for (int i = 0; i < 2; ++i)
        {
            now += 1000;
            dl.clear();
            shell->frame(dl, now);
        }
    }
    void changed()
    {
        ++plugin.changes;
        settle();
    }
    void send(hal::ControlEvent e)
    {
        now += 1;
        shell->dispatch(e, now);
        settle();
    }
    void touch(float x, float y, std::int16_t phase)
    {
        const auto lx = static_cast<std::int16_t>(std::lround(x / gui::touch::kToCanvas));
        const auto ly = static_cast<std::int16_t>(std::lround(y / gui::touch::kToCanvas));
        send({Kind::Touch, sp16::Control::Screen, phase, 0, 0, lx, ly});
    }
    void tap(float x, float y)
    {
        touch(x, y, gui::touch::kDown);
        touch(x, y, gui::touch::kUp);
    }
    const gui::DrawCmd* image() const
    {
        for (const auto& c : dl.commands())
            if (c.op == gui::DrawCmd::Op::Image)
                return &c;
        return nullptr;
    }
    bool drew(std::string_view t) const
    {
        for (const auto& c : dl.commands())
            if (c.op == gui::DrawCmd::Op::Text && dl.textOf(c) == t)
                return true;
        return false;
    }
    const gui::UiCommand* last(std::string_view id) const
    {
        for (auto it = sent.rbegin(); it != sent.rend(); ++it)
            if (it->id == id)
                return &*it;
        return nullptr;
    }
    std::size_t count(std::string_view id) const
    {
        return static_cast<std::size_t>(
            std::count_if(sent.begin(), sent.end(), [id](const auto& c) { return c.id == id; }));
    }
};
} // namespace

TEST_CASE("fx ducker: a tap on SOURCE opens the track list and a choice sets the source", "[snapshot][fx]")
{
    Panel p;
    REQUIRE(p.values.spec("fx1.ducker.type1") != nullptr);
    REQUIRE(p.shell->open("track.fx1"));
    p.settle();
    CHECK(p.drew("SOURCE"));
    CHECK_FALSE(p.drew("TRACK 5")); // the cell shows TRACK 1; the list is closed
    p.tap(24 + 208 + 96, 280); // option cell 2 (x = 24 + 208·(n−1), y 240, 192 × 80)
    REQUIRE(p.drew("TRACK 5")); // the list: TRACK 1–16
    CHECK(p.drew("TRACK 6"));
    // Turn to TRACK 5 and push: the list's choice writes the parameter of the selected track.
    p.send({Kind::Turn, sp16::Control::Selector, 4});
    p.send({Kind::Press, sp16::Control::SelectorPush, 1});
    CHECK_FALSE(p.drew("TRACK 6")); // closed; the cell shows TRACK 5
    CHECK(p.values.get("fx1.ducker.type1", p.shell->state().trackScope()) == 4.0f);
}
