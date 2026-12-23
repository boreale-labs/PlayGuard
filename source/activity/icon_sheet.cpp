// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/icon_sheet.hpp"

#include <algorithm>
#include <format>
#include <map>
#include <memory>

#include <aurore/cadran/ui/action_sheet.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/cadran_modal.hpp>
#include <aurore/cadran/view/cadran_icon.hpp>

#include "action/atlas_cover_flow.hpp"
#include "action/forwarder_flow.hpp"
#include "core/album.h"
#include "core/calendar.h"
#include "core/game_control.h"
#include "ui/play_text.hpp"
#include "ui/play_ui.hpp"
#include "util/date.hpp"
#include "util/forwarder_icon.hpp"
#include "util/forwarder_library.hpp"
#include "util/icon_cache.hpp"
#include "util/number.hpp"
#include "util/paths.hpp"

using namespace aurore::literals;

namespace icon_sheet
{
namespace
{
namespace kit = cadran::kit;

constexpr int   COLUMNS = 4;
constexpr float TILE = 116;          // a cell's icon
constexpr float CELL_PAD = 6;        // around it, the focus's room
constexpr float CELL_GAP = 8;
constexpr float GRID_PAD = 20;
constexpr float PANEL_W = 1040;
constexpr float PANEL_H = 548;
constexpr float NOW_PX = 88;         // what the HOME menu shows now
constexpr float AFTER_PX = 184;      // what it will show
// A screenshot kept small for its cell: as wide as gives a cell's square
// (thirty of them about 3.5 MB, the album's thumbnails being 320 wide).
constexpr int   THUMB_W = 228;
constexpr int   TILE_PX = 128;       // a cell's pixels (drawn at TILE)

struct Pixels
{
    std::vector<uint8_t> rgba;
    int w = 0, h = 0;
};

// One choice: the .nro's own icon (`shot` empty), one of PlayGuard's
// library, a game's cover from Atlas, or a screenshot.
struct Choice
{
    std::string shot;          // "sdmc:/Nintendo/Album/…", or "lib:<id>"
    std::string lib;           // that library icon's id ("" for the others)
    int         x = forwarders::ICON_X_MIDDLE;
    bool        seconds = false;   // another taken the same minute: its time to the second
    bool        cover = false;     // a cover from Atlas (`game`: whose)
    bool        ask = false;       // no picture: the press that asks for the covers
    std::string game;          // the game it was taken in ("" unknown)
    bool        no_game = false;   // taken outside a game (the HOME menu, an applet)
    bool        file = false;      // a picture of the SD card's icons folder (not a screenshot)
    bool        bad = false;       // a file that could not be decoded (read, and nothing came out)
    Pixels      small;         // its thumbnail (the .nro's own: its icon)
    aurore::Image* image = nullptr;
    aurore::Box*   cell = nullptr;

    // A picture whose square L and R move: the others are square already.
    bool slides() const { return !shot.empty() && lib.empty() && !cover; }
};

// `image` shows the `px`-square pixels `rgba`, in a texture of its own
// (updated in place when it has one of that size already).
void show_pixels(aurore::Image* image, const std::vector<uint8_t>& rgba, int px)
{
    if (!image) return;
    if (rgba.size() != (size_t)px * px * 4) {
        aurore::Logger::error("Icon picker: {} bytes for a {}-px square", rgba.size(), px);
        return;
    }
    image->setScalingType(aurore::ImageScalingType::FIT);
    image->setImageFromRGBA(rgba.data(), px, px);
}

// An image of the app's resources ("img/…"), as its bytes.
std::vector<uint8_t> asset_bytes(const std::string& path)
{
    std::string bytes;
    if (!paths::read_file(std::string(AURORE_ASSET("")) + path, bytes)) return {};
    return std::vector<uint8_t>(bytes.begin(), bytes.end());
}

// "Today", "Yesterday", the day's name in the last week, else its date.
std::string day_word(const forwarders_logic::ShotTime& t, bool caption)
{
    const std::string today = ui::today_date();
    int days = 99;
    if (today.size() == 10)
        days = forwarders_logic::days_before(t, number::parse<int>(today.substr(0, 4)).value_or(0),
                                             number::parse<int>(today.substr(5, 2)).value_or(0),
                                             number::parse<int>(today.substr(8, 2)).value_or(0));
    const std::string ymd = std::format("{:04}-{:02}-{:02}", t.year, t.month, t.day);
    if (days == 0) return "playguard/forwarders/icon_today"_i18n;
    if (days == 1) return "playguard/forwarders/icon_yesterday"_i18n;
    if (days > 1 && days < 7)
        return ui::day_name(calendar_weekday(calendar_days_from_civil(t.year, (unsigned)t.month, (unsigned)t.day)));
    return caption ? ymd : kit::long_date(ymd);
}

void push(Subject subject, std::vector<std::string> shots, const forwarder_flow::IconFilesFound& files,
          std::function<void(const std::string&, int)> done, bool at_covers);

class Sheet : public aurore::Box
{
  public:
    // `at_covers`: opened again once the covers from Atlas are there, on the first.
    Sheet(Subject what, std::vector<std::string> shots, forwarder_flow::IconFilesFound files,
          std::function<void(const std::string&, int)> on_done, bool at_covers)
        : aurore::Box(aurore::Axis::COLUMN), subject(std::move(what)), done(std::move(on_done)), album(shots), dropped(std::move(files))
    {
        // Its original first, then PlayGuard's library (the one its name
        // suggests first), the covers from Atlas, the screenshots and the pictures of the SD
        // card's icons folder; the one in use focused.
        this->choices.push_back(Choice{});
        if (this->subject.library) {
            const auto               ids = forwarder_library::ids();
            std::vector<std::string> library(ids.begin(), ids.end());
            const auto first = std::find(library.begin(), library.end(), this->subject.suggested);
            if (first != library.end()) std::rotate(library.begin(), first, first + 1);
            for (const std::string& lib_id : library) {
                Choice c;
                c.lib = lib_id;
                c.shot = forwarder_library::ref_of(lib_id);
                this->add(std::move(c));
            }
            this->end_part("playguard/forwarders/icon_library"_i18n);
        }
        if (this->subject.covers) this->add_covers();
        const size_t covers_from = this->parts.empty() ? 0 : this->parts.back().from;
        if (this->subject.pictures_first) this->add_pictures();
        const std::vector<bool> same = forwarders_logic::same_minute(shots);
        for (size_t i = 0; i < shots.size(); i++) {
            Choice c;
            c.shot = shots[i];
            c.seconds = same[i];
            this->add(std::move(c));
        }
        this->end_part("playguard/forwarders/icon_album"_i18n);
        if (shots.empty()) this->parts.back().notes.push_back("playguard/forwarders/icon_none"_i18n);
        if (!this->subject.pictures_first) this->add_pictures();
        // In use: its original, a library icon, a screenshot or a picture
        // (none of these when it is older than the newest thirty, or gone).
        this->in_use = !this->subject.chosen ? 0 : this->focus ? this->focus : this->choices.size();
        if (at_covers && covers_from < this->choices.size()) this->focus = covers_from;

        this->setId("cadran_sheet");
        this->setThemeColor("backgroundColor", "aurore/backdrop");
        this->setAlignItems(aurore::AlignItems::STRETCH);
        this->addView(ui::sheet_outside(0, true));

        auto* panel = new aurore::Box(aurore::Axis::COLUMN);
        panel->setWidth(PANEL_W);
        panel->setHeight(PANEL_H);
        panel->setCornerRadius(kit::corner(cadran::PICKER_CORNER));
        panel->setThemeColor("backgroundColor", "cadran/surf");
        panel->setThemeColor("borderColor", "cadran/line");
        panel->setBorderThickness(1);
        panel->setAlignItems(aurore::AlignItems::STRETCH);
        panel->addView(this->header());

        auto* body = new aurore::Box(aurore::Axis::ROW);
        body->setGrow(1);
        body->setAlignItems(aurore::AlignItems::STRETCH);
        body->addView(this->grid());
        body->addView(this->preview());
        panel->addView(body);

        auto* line = new aurore::Box(aurore::Axis::ROW);
        line->setJustifyContent(aurore::JustifyContent::CENTER);
        line->setShrink(0);
        line->addView(ui::sheet_outside(0, true));
        line->addView(panel);
        line->addView(ui::sheet_outside(0, true));
        this->addView(line);
        this->addView(ui::sheet_outside(20, false));   // the gap above the hints
        this->addView(new aurore::BottomBar());

        this->registerAction("hints/back"_i18n, aurore::BUTTON_B, [](aurore::View*) {
            ui::close_sheet(nullptr);
            return true;
        }, false, false, aurore::SOUND_BACK);
        this->registerAction("playguard/forwarders/icon_own"_i18n, aurore::BUTTON_Y, [this](aurore::View*) {
            this->choose(0);
            return true;
        });
        this->registerAction("playguard/forwarders/icon_jump"_i18n, aurore::BUTTON_X, [this](aurore::View*) {
            this->jump();
            return true;
        });
        this->registerAction("playguard/forwarders/icon_move"_i18n, aurore::BUTTON_RB, [this](aurore::View*) {
            this->move(1);
            return true;
        }, false, true);
        this->registerAction("playguard/forwarders/icon_move"_i18n, aurore::BUTTON_LB, [this](aurore::View*) {
            this->move(-1);
            return true;
        }, true, true);
#if !defined(__SWITCH__) && !defined(__EMSCRIPTEN__)
        // The desktop build: the keyboard has no X, Y, L or R; its x, y, q
        // and e.
        this->registerAction(aurore::AuroreKeyCombination(aurore::AURORE_KBD_KEY_X), [this](aurore::View*) {
            this->jump();
            return true;
        });
        this->registerAction(aurore::AuroreKeyCombination(aurore::AURORE_KBD_KEY_Y), [this](aurore::View*) {
            this->choose(0);
            return true;
        });
        this->registerAction(aurore::AuroreKeyCombination(aurore::AURORE_KBD_KEY_Q), [this](aurore::View*) {
            this->move(-1);
            return true;
        });
        this->registerAction(aurore::AuroreKeyCombination(aurore::AURORE_KBD_KEY_E), [this](aurore::View*) {
            this->move(1);
            return true;
        });
#endif

        this->load();
    }

    bool isTranslucent() override { return true; }

    aurore::View* getDefaultFocus() override
    {
        if (this->focus < this->choices.size() && this->choices[this->focus].cell) return this->choices[this->focus].cell;
        return aurore::Box::getDefaultFocus();
    }

  private:
    // A part of the grid: its title, its choices, and what is said under them.
    struct Part
    {
        std::string heading;
        size_t from = 0, to = 0;
        std::vector<std::string> notes;
    };

    void add(Choice c)
    {
        if (this->subject.chosen && c.shot == this->subject.picture) {
            if (c.slides()) c.x = this->subject.x;
            this->focus = this->choices.size();
        }
        this->choices.push_back(std::move(c));
    }

    // The choices added since the last part, as one.
    void end_part(const std::string& heading)
    {
        this->parts.push_back({ heading, this->parts.empty() ? 0 : this->parts.back().to, this->choices.size(), {} });
    }

    // The games' covers from Atlas: those that can be shown, then, until the
    // parent asked for them, the cell that does.
    void add_covers()
    {
        const size_t from = this->choices.size();
        bool used = false;
        for (const atlas_cover_flow::Cover& one : atlas_cover_flow::offered()) {
            Choice c;
            c.shot = one.icon;
            c.cover = true;
            c.game = one.game;
            used = used || c.shot == this->subject.picture;
            this->add(std::move(c));
        }
        // The one in use, of a game no longer listed.
        if (!used && !atlas_covers::name_of_ref(this->subject.picture).empty()) {
            Choice c;
            c.shot = this->subject.picture;
            c.cover = true;
            this->add(std::move(c));
        }
        const bool none = this->choices.size() == from;
        if (!atlas_cover_flow::asked()) {
            Choice c;
            c.ask = true;
            this->choices.push_back(std::move(c));
        }
        this->end_part("playguard/forwarders/icon_atlas"_i18n);
        if (!atlas_cover_flow::asked()) this->parts.back().notes.push_back("playguard/forwarders/icon_atlas_hint"_i18n);
        else if (none) this->parts.back().notes.push_back("playguard/forwarders/icon_atlas_none"_i18n);
    }

    void add_pictures()
    {
        for (const std::string& path : this->dropped.paths) {
            Choice c;
            c.shot = path;
            c.file = true;
            this->add(std::move(c));
        }
        this->end_part("playguard/forwarders/icon_files"_i18n);
        std::vector<std::string>& notes = this->parts.back().notes;
        if (this->dropped.paths.empty())
            notes.push_back(aurore::getStr("playguard/forwarders/icon_files_none", forwarder_flow::icon_files_folder()));
        if (this->dropped.counted.skipped() > 0)
            notes.push_back(aurore::getStr("playguard/forwarders/icon_files_skipped", this->dropped.counted.skipped(),
                                           (int)(forwarders_logic::ICON_FILE_MAX_BYTES >> 20)));
    }

    const Subject subject;
    std::function<void(const std::string&, int)> done;
    std::vector<Choice> choices;
    size_t focus = 0, in_use = 0;
    std::vector<std::string> album;           // the screenshots given, to open the sheet again
    bool asking = false;                      // Atlas' list is being read
    forwarder_flow::IconFilesFound dropped;   // the icons folder's pictures, and what was left out
    std::vector<Part> parts;
    Pixels shield;                // the badge drawn over the "after" of a protected one
    std::shared_ptr<bool> alive = std::make_shared<bool>(true);

    // The one in focus, in full once read: a sharper "after" than its thumbnail.
    std::string full_shot;
    Pixels      full;
    bool        reading_full = false;

    aurore::Image* now = nullptr;
    aurore::Image* after = nullptr;
    aurore::Label* title = nullptr;
    aurore::Label* when = nullptr;
    aurore::Box*   frame_row = nullptr;
    std::vector<aurore::Box*> frame_dots;

    aurore::Box* header()
    {
        auto* head = new aurore::Box(aurore::Axis::COLUMN);
        head->setPadding(20, 36, 18, 36);
        head->setThemeColor("lineColor", "cadran/line");
        head->setLineBottom(1);
        head->setShrink(0);
        aurore::Label* name = kit::label(this->subject.title, 22, "cadran/text");
        name->setSingleLine(true);
        head->addView(name);
        aurore::Label* sub = kit::label(this->subject.name, kit::TEXT_META, "cadran/text2");
        sub->setSingleLine(true);
        sub->setMarginTop(5);
        head->addView(sub);
        return head;
    }

    aurore::View* grid()
    {
        auto* frame = new aurore::ScrollingFrame();
        frame->setWidth(GRID_PAD * 2 + COLUMNS * (TILE + 2 * CELL_PAD) + (COLUMNS - 1) * CELL_GAP);
        frame->setShrink(0);
        frame->setScrollingBehavior(aurore::ScrollingBehavior::CENTERED);
        auto* column = new aurore::Box(aurore::Axis::COLUMN);
        column->setPadding(GRID_PAD, GRID_PAD, GRID_PAD, GRID_PAD);
        // Each part, its title then its lines of cells (the original icon in
        // the first), or what to do when it is empty.
        std::vector<std::vector<size_t>> lines;
        auto part = [this, column, &lines](const std::string& heading, size_t from, size_t to) {
            auto* kicker = new aurore::Label();
            kit::set_kicker(kicker, heading);
            kicker->setSingleLine(true);
            kicker->setMargins(lines.empty() ? 0 : 22, 0, 10, CELL_PAD);
            column->addView(kicker);
            aurore::Box* line = nullptr;
            for (size_t i = from; i < to; i++) {
                if ((i - from) % COLUMNS == 0) {
                    line = new aurore::Box(aurore::Axis::ROW);
                    if (i > from) line->setMarginTop(CELL_GAP);
                    column->addView(line);
                    lines.emplace_back();
                }
                aurore::Box* cell = this->cell(i);
                if ((i - from) % COLUMNS) cell->setMarginLeft(CELL_GAP);
                line->addView(cell);
                lines.back().push_back(i);
            }
        };
        auto note = [column](const std::string& text) {
            aurore::Label* l = kit::label(text, kit::TEXT_META, "cadran/text3");
            l->setMargins(8, 0, 0, CELL_PAD);
            l->setMaxWidth(COLUMNS * (TILE + 2 * CELL_PAD));
            column->addView(l);
        };
        for (const Part& p : this->parts) {
            part(p.heading, p.from, p.to);
            for (const std::string& text : p.notes) note(text);
        }
        // Up and down: the same column of the line above or below, else its
        // last cell.
        for (size_t l = 0; l < lines.size(); l++) {
            for (size_t c = 0; c < lines[l].size(); c++) {
                aurore::Box* cell = this->choices[lines[l][c]].cell;
                if (l > 0)
                    cell->setCustomNavigationRoute(aurore::FocusDirection::UP,
                                                   this->choices[lines[l - 1][std::min(c, lines[l - 1].size() - 1)]].cell);
                if (l + 1 < lines.size())
                    cell->setCustomNavigationRoute(aurore::FocusDirection::DOWN,
                                                   this->choices[lines[l + 1][std::min(c, lines[l + 1].size() - 1)]].cell);
            }
        }
        frame->setContentView(column);
        return frame;
    }

    // X: from one part to the next, to the first of it, and back round.
    void jump()
    {
        std::vector<size_t> starts;
        for (const Part& p : this->parts)
            if (p.from < p.to) starts.push_back(p.from);
        size_t part = 0;
        for (size_t i = 0; i < starts.size(); i++)
            if (this->focus >= starts[i]) part = i;
        const size_t to = starts[(part + 1) % starts.size()];
        if (to != this->focus && this->choices[to].cell) aurore::Application::giveFocus(this->choices[to].cell);
    }

    aurore::Box* cell(size_t index)
    {
        Choice& c = this->choices[index];
        auto* cell = new aurore::Box(aurore::Axis::COLUMN);
        cell->setAlignItems(aurore::AlignItems::CENTER);
        cell->setPadding(CELL_PAD, CELL_PAD, CELL_PAD, CELL_PAD);
        cell->setCornerRadius(16);
        cell->setHighlightCornerRadius(18);
        cell->setFocusable(true);
        auto* slot = new aurore::Box();
        slot->setWidth(TILE);
        slot->setHeight(TILE);
        auto* image = new aurore::Image();
        image->setWidth(TILE);
        image->setHeight(TILE);
        image->setCornerRadius(kit::RADIUS_ICON + 4);
        image->setThemeColor("backgroundColor", "cadran/well");
        slot->addView(image);
        if (c.ask) {
            CadranIcon* globe = kit::icon("globe", 44, "cadran/teal");
            globe->setPositionType(aurore::PositionType::ABSOLUTE);
            globe->setPositionTop((TILE - 44) / 2);
            globe->setPositionLeft((TILE - 44) / 2);
            slot->addView(globe);
        }
        // The one the HOME menu shows: its check on its corner.
        if (index == this->in_use) {
            auto* badge = new aurore::Box();
            badge->setPositionType(aurore::PositionType::ABSOLUTE);
            badge->setPositionTop(TILE - 30);
            badge->setPositionLeft(TILE - 30);
            badge->setWidth(26);
            badge->setHeight(26);
            badge->setCornerRadius(13);
            badge->setThemeColor("backgroundColor", "cadran/teal");
            badge->setJustifyContent(aurore::JustifyContent::CENTER);
            badge->setAlignItems(aurore::AlignItems::CENTER);
            badge->addView(kit::icon("check", 16, "cadran/surf"));
            slot->addView(badge);
        }
        cell->addView(slot);
        aurore::Label* caption = kit::label(this->caption(c), 14, index == this->in_use ? "cadran/teal" : "cadran/text2");
        caption->setSingleLine(true);
        caption->setMaxWidth(TILE);
        caption->setMarginTop(6);
        cell->addView(caption);
        cell->getFocusEvent()->subscribe([this, index](aurore::View*) { this->select(index); });
        cell->registerClickAction([this, index](aurore::View*) {
            this->choose(index);
            return true;
        });
        cell->addGestureRecognizer(new aurore::TapGestureRecognizer(cell));
        c.image = image;
        c.cell = cell;
        return cell;
    }

    std::string caption(const Choice& c) const
    {
        if (c.ask) return "playguard/forwarders/icon_atlas_ask"_i18n;
        if (c.shot.empty()) return "playguard/forwarders/icon_own"_i18n;
        if (c.cover) return c.game.empty() ? "playguard/forwarders/icon_atlas"_i18n : c.game;
        if (!c.lib.empty()) return aurore::getStr("playguard/forwarders/icon_lib/" + c.lib);
        if (c.file) return forwarders_logic::icon_file_title(c.shot);
        forwarders_logic::ShotTime t;
        if (!forwarders_logic::shot_time(c.shot, t)) return forwarders_logic::file_title(c.shot);
        return day_word(t, true);
    }

    // Beside the grid: now, then after; the game and when; the frame's place.
    aurore::Box* preview()
    {
        auto* side = new aurore::Box(aurore::Axis::COLUMN);
        side->setGrow(1);
        side->setWidth(0);
        side->setPadding(26, 32, 24, 28);
        side->setThemeColor("lineColor", "cadran/line");
        side->setLineLeft(1);
        auto* kicker = new aurore::Label();
        kit::set_kicker(kicker, "playguard/forwarders/icon_preview"_i18n);
        kicker->setSingleLine(true);
        side->addView(kicker);

        auto* pair = new aurore::Box(aurore::Axis::ROW);
        pair->setAlignItems(aurore::AlignItems::FLEX_END);
        pair->setMarginTop(18);
        auto figure = [](float px, const std::string& label, aurore::Image** out) {
            auto* box = new aurore::Box(aurore::Axis::COLUMN);
            box->setAlignItems(aurore::AlignItems::CENTER);
            auto* image = new aurore::Image();
            image->setWidth(px);
            image->setHeight(px);
            image->setCornerRadius(px * 0.14f);
            image->setThemeColor("backgroundColor", "cadran/well");
            box->addView(image);
            aurore::Label* l = kit::label(label, 14, "cadran/text3");
            l->setSingleLine(true);
            l->setMarginTop(8);
            box->addView(l);
            *out = image;
            return box;
        };
        pair->addView(figure(NOW_PX, "playguard/forwarders/icon_now"_i18n, &this->now));
        CadranIcon* arrow = kit::icon("chevron-right", 22, "cadran/text3");
        arrow->setMargins(0, 18, 26 + NOW_PX / 2 - 11, 18);
        pair->addView(arrow);
        pair->addView(figure(AFTER_PX, "playguard/forwarders/icon_after"_i18n, &this->after));
        side->addView(pair);

        this->title = kit::label("", 20, "cadran/text");
        this->title->setSingleLine(true);
        this->title->setMarginTop(22);
        side->addView(this->title);
        this->when = kit::label("", kit::TEXT_META, "cadran/text2");
        this->when->setSingleLine(true);
        this->when->setMarginTop(4);
        side->addView(this->when);

        // Where the square sits along the screenshot: five places, L and R.
        this->frame_row = new aurore::Box(aurore::Axis::ROW);
        this->frame_row->setAlignItems(aurore::AlignItems::CENTER);
        this->frame_row->setMarginTop(18);
        aurore::Box* l = kit::key("L", 24);
        l->setMarginRight(10);
        l->addGestureRecognizer(new aurore::TapGestureRecognizer(l, [this]() { this->move(-1); }));
        this->frame_row->addView(l);
        for (int i = 0; i < 5; i++) {
            auto* dot = new aurore::Box();
            dot->setWidth(10);
            dot->setHeight(10);
            dot->setCornerRadius(5);
            dot->setMarginRight(i < 4 ? 8 : 10);
            this->frame_dots.push_back(dot);
            this->frame_row->addView(dot);
        }
        aurore::Box* r = kit::key("R", 24);
        r->addGestureRecognizer(new aurore::TapGestureRecognizer(r, [this]() { this->move(1); }));
        this->frame_row->addView(r);
        aurore::Label* hint = kit::label("playguard/forwarders/icon_move"_i18n, kit::TEXT_META, "cadran/text3");
        hint->setSingleLine(true);
        hint->setMarginLeft(12);
        this->frame_row->addView(hint);
        side->addView(this->frame_row);
        return side;
    }

    void select(size_t index)
    {
        if (index >= this->choices.size()) return;
        this->focus = index;
        const Choice& c = this->choices[index];
        if (c.ask) {
            this->title->setText("playguard/forwarders/icon_atlas"_i18n);
            this->when->setText(this->asking ? "playguard/forwarders/icon_atlas_wait"_i18n : "playguard/forwarders/icon_atlas_ask"_i18n);
        } else if (c.cover) {
            this->title->setText(this->caption(c));
            this->when->setText(c.bad ? "playguard/forwarders/icon_file_unreadable"_i18n : "playguard/forwarders/icon_atlas_note"_i18n);
        } else if (c.shot.empty()) {
            this->title->setText("playguard/forwarders/icon_own"_i18n);
            this->when->setText(this->subject.own_note);
        } else if (!c.lib.empty()) {
            this->title->setText(aurore::getStr("playguard/forwarders/icon_lib/" + c.lib));
            this->when->setText(c.lib == this->subject.suggested ? "playguard/forwarders/icon_suggested"_i18n
                                                         : "playguard/forwarders/icon_lib_note"_i18n);
        } else if (c.file) {
            // A picture dropped on the card: its name, then its size once read in full.
            this->title->setText(forwarders_logic::icon_file_title(c.shot));
            if (c.bad) this->when->setText("playguard/forwarders/icon_file_unreadable"_i18n);
            else if (c.shot == this->full_shot && this->full.w > 0)
                this->when->setText(aurore::getStr("playguard/forwarders/icon_file_when", this->full.w, this->full.h));
            else this->when->setText("playguard/forwarders/icon_file_note"_i18n);
        } else {
            this->title->setText(!c.game.empty() ? c.game
                                 : c.no_game     ? "playguard/forwarders/icon_no_game"_i18n
                                                 : "playguard/forwarders/icon_shot"_i18n);
            forwarders_logic::ShotTime t;
            if (forwarders_logic::shot_time(c.shot, t)) {
                const std::string at = c.seconds ? std::format("{:02}:{:02}:{:02}", t.hour, t.minute, t.second)
                                                 : date::hh_mm(t.hour, t.minute);
                this->when->setText(aurore::getStr("playguard/forwarders/icon_when", day_word(t, false), at));
            } else {
                this->when->setText(forwarders_logic::file_title(c.shot));
            }
        }
        this->frame_row->setVisibility(c.slides() ? aurore::Visibility::VISIBLE : aurore::Visibility::INVISIBLE);
        for (size_t i = 0; i < this->frame_dots.size(); i++)
            this->frame_dots[i]->setThemeColor("backgroundColor", (int)i == (c.x + 12) / 25 ? "cadran/teal" : "cadran/line");
        this->draw_after();
        if (!c.shot.empty() && c.lib.empty() && c.shot != this->full_shot) this->read_full(c.shot);
    }

    // The "after" of the one in focus: in full once read, else its
    // thumbnail; protected, with the badge the HOME menu will show on it.
    void draw_after()
    {
        const Choice& c = this->choices[this->focus];
        const Pixels& p = !c.shot.empty() && c.shot == this->full_shot && !this->full.rgba.empty() ? this->full : c.small;
        if (p.rgba.empty()) {
            this->after->clear();
            return;
        }
        std::vector<uint8_t> rgba = forwarder_icon::square_rgba(p.rgba.data(), p.w, p.h, c.x, 256);
        if (this->subject.badge && !this->shield.rgba.empty())
            forwarder_icon::draw_over(rgba, 256, this->shield.rgba.data(), this->shield.w, this->shield.h);
        show_pixels(this->after, rgba, 256);
    }

    void draw_cell(size_t index)
    {
        const Choice& c = this->choices[index];
        if (c.small.rgba.empty()) return;
        show_pixels(c.image, forwarder_icon::square_rgba(c.small.rgba.data(), c.small.w, c.small.h, c.x, TILE_PX), TILE_PX);
        // What the HOME menu shows now: the one in use, its square where it was.
        if (index == this->in_use && !this->subject.now) {
            const int x = c.slides() ? this->subject.x : forwarders::ICON_X_MIDDLE;
            show_pixels(this->now, forwarder_icon::square_rgba(c.small.rgba.data(), c.small.w, c.small.h, x, TILE_PX), TILE_PX);
        }
    }

    void move(int step)
    {
        if (this->focus >= this->choices.size()) return;
        Choice& c = this->choices[this->focus];
        if (!c.slides()) return;
        const int x = forwarders_logic::icon_x_step(c.x, step);
        if (x == c.x) return;
        c.x = x;
        this->draw_cell(this->focus);
        this->select(this->focus);
    }

    void choose(size_t index)
    {
        if (index >= this->choices.size()) return;
        const Choice& c = this->choices[index];
        if (c.ask) {
            this->ask_covers();
            return;
        }
        // Not downloaded yet, or not to be had.
        if (c.cover && c.small.rgba.empty()) {
            aurore::Logger::debug("Icon picker: {} not there{}", c.shot, c.bad ? ", and not to be had" : " yet");
            if (c.bad) ui::error("playguard/forwarders/icon_atlas_err"_i18n);
            return;
        }
        if (c.file && c.bad) {
            aurore::Logger::warning("Icon picker: {} refused, it cannot be decoded", c.shot);
            ui::error("playguard/forwarders/icon_file_bad"_i18n);
            return;
        }
        aurore::Logger::debug("Icon picker: {} chosen (square at {})", c.shot.empty() ? "the original" : c.shot, c.x);
        const bool same = c.shot.empty() ? !this->subject.chosen
                                         : this->subject.chosen && c.shot == this->subject.picture && c.x == this->subject.x;
        std::function<void()> then;
        if (!same) {
            const auto picked = this->done;
            const std::string shot = c.shot;
            const int x = c.x;
            then = [picked, shot, x]() {
                if (picked) picked(shot, x);
            };
        }
        ui::close_sheet(then);
    }

    // What is sent, and to whom, read before anything is; then the list, and
    // the sheet again with the covers it names.
    void ask_covers()
    {
        if (this->asking) return;
        std::weak_ptr<bool> weak = this->alive;
        ui::confirm("playguard/forwarders/icon_atlas"_i18n + "\n\n" +
                        aurore::getStr("playguard/forwarders/icon_atlas_what", (int)atlas_covers::OFFERED_MAX),
                    "playguard/forwarders/icon_atlas_go"_i18n, [this, weak]() {
            if (weak.expired()) return;
            this->asking = true;
            this->select(this->focus);
            atlas_cover_flow::ask([this, weak](bool ok) {
                if (weak.expired()) return;
                this->asking = false;
                this->select(this->focus);
                if (!ok) {
                    ui::error("playguard/forwarders/icon_atlas_err"_i18n);
                    return;
                }
                ui::close_sheet([what = this->subject, shots = this->album, files = this->dropped, picked = this->done]() {
                    push(what, shots, files, picked, true);
                });
            });
        });
    }

    // The covers, each shown as it comes: from the SD card, else downloaded
    // when they were asked for (on a thread of its own, never the icons' queue).
    void load_covers()
    {
        std::vector<std::pair<size_t, std::string>> wanted;
        for (size_t i = 0; i < this->choices.size(); i++)
            if (this->choices[i].cover) wanted.emplace_back(i, this->choices[i].shot);
        if (wanted.empty()) return;
        std::weak_ptr<bool> weak = this->alive;
        ui::in_background("Atlas covers", [this, weak, wanted, online = atlas_cover_flow::asked()]() {
            bool reachable = online;
            for (const auto& [i, icon] : wanted) {
                if (weak.expired() || ui::quitting()) return;
                std::vector<uint8_t> picture;
                if (!reachable) picture = atlas_cover_flow::read(icon);
                // The others would wait as long for a server that does not answer.
                else if (atlas_cover_flow::get(icon, &picture) == atlas_covers::Answer::Failed) reachable = false;
                Pixels p = picture.empty() ? Pixels() : small_copy(picture, TILE_PX);
                aurore::sync([this, weak, i = i, p]() {
                    if (weak.expired()) return;
                    this->choices[i].small = p;
                    this->choices[i].bad = p.rgba.empty();
                    this->draw_cell(i);
                    if (i != this->focus) return;
                    this->full_shot.clear();   // to be read in full now that it is there
                    this->select(i);
                });
            }
        });
    }

    // Off the UI thread: the original icon, the library's and the badge,
    // the games, then each screenshot's thumbnail, each shown as it comes.
    void load()
    {
        std::weak_ptr<bool> weak = this->alive;
        std::vector<std::string> shots;   // "" for the original, the library's and the covers
        std::vector<bool>        files;
        std::vector<std::string> library;
        this->load_covers();
        for (const Choice& c : this->choices) {
            shots.push_back(c.lib.empty() && !c.cover ? c.shot : "");
            files.push_back(c.file);
            if (!c.lib.empty()) library.push_back(c.lib);   // right after the original
        }
        aurore::async([this, weak, shots, files, library, read_own = this->subject.own, read_now = this->subject.now]() {
            Pixels own, shown;
            own.rgba = forwarder_icon::rgba_of(read_own(), own.w, own.h);
            if (read_now) shown.rgba = forwarder_icon::rgba_of(read_now(), shown.w, shown.h);
            // Its copy gone or damaged: the original is what the screens show.
            if (read_now && shown.rgba.empty()) shown = own;
            auto icons = std::make_shared<std::vector<Pixels>>();
            for (const std::string& lib_id : library) {
                Pixels p;
                p.rgba = forwarder_icon::rgba_of(asset_bytes(forwarder_library::asset_of(lib_id)), p.w, p.h);
                icons->push_back(std::move(p));
            }
            Pixels mark;
            mark.rgba = forwarder_icon::rgba_of(asset_bytes(forwarder_library::BADGE), mark.w, mark.h);
            // The icons first, whatever caps:a and ns answer (or wait for) below:
            // a cell is never blank because the games are slow to name.
            aurore::sync([this, weak, own, shown, icons, mark]() {
                if (weak.expired()) return;
                this->shield = mark;
                this->choices[0].small = own;
                this->draw_cell(0);
                if (!shown.rgba.empty())
                    show_pixels(this->now, forwarder_icon::square_rgba(shown.rgba.data(), shown.w, shown.h, forwarders::ICON_X_MIDDLE, TILE_PX), TILE_PX);
                for (size_t i = 0; i < icons->size() && i + 1 < this->choices.size(); i++) {
                    this->choices[i + 1].small = (*icons)[i];
                    this->draw_cell(i + 1);
                }
                this->select(this->focus);
            });
            // The games, from caps:a; their names from ns, once each.
            std::vector<AlbumShot> found(512);
            found.resize(album_shots_of_games(found.data(), found.size()));
            std::map<std::string, u64> game_of;
            for (const AlbumShot& a : found) game_of[a.stamp] = a.app_id;
            std::map<u64, std::string> names;
            auto games = std::make_shared<std::vector<std::pair<std::string, bool>>>();
            for (size_t n = 0; n < shots.size(); n++) {
                const std::string& s = shots[n];
                const auto it = s.empty() || files[n] ? game_of.end() : game_of.find(forwarders_logic::shot_stamp(s));
                if (it == game_of.end()) {
                    games->push_back({ "", false });
                    continue;
                }
                if (!it->second) {
                    games->push_back({ "", true });
                    continue;
                }
                if (!names.count(it->second)) {
                    char name[CORE_GAME_NAME_MAX] = {};
                    core_game_control(it->second, name, sizeof(name), nullptr, 0, nullptr, nullptr);
                    names[it->second] = name;
                }
                games->push_back({ names[it->second], false });
            }
            aurore::sync([this, weak, games]() {
                if (weak.expired()) return;
                for (size_t i = 0; i < games->size() && i < this->choices.size(); i++) {
                    if (this->choices[i].cover) continue;
                    this->choices[i].game = (*games)[i].first;
                    this->choices[i].no_game = (*games)[i].second;
                }
                this->select(this->focus);
            });
            for (size_t i = 0; i < shots.size(); i++) {
                if (weak.expired()) return;
                if (shots[i].empty()) continue;
                const bool file = files[i];
                Pixels p = small_of(shots[i], !file);
                if (file) aurore::Logger::debug("Icon picker: picture {} read as {}x{}", shots[i], p.w, p.h);
                aurore::sync([this, weak, i, p, file]() {
                    if (weak.expired()) return;
                    this->choices[i].small = p;
                    this->choices[i].bad = file && p.rgba.empty();
                    this->draw_cell(i);
                    if (i == this->focus) this->draw_after();
                });
            }
        });
    }

    // A screenshot small: its Exif thumbnail, else itself shrunk to as wide.
    // A dropped picture is read itself (`exif`: false), its thumbnail being a
    // photo's, which may not have its shape.
    static Pixels small_of(const std::string& shot, bool exif = true)
    {
        const std::vector<uint8_t> jpeg = forwarder_flow::shot_bytes(shot);
        if (jpeg.empty()) return {};
        std::vector<uint8_t> thumb = exif ? forwarder_icon::exif_thumbnail(jpeg) : std::vector<uint8_t>();
        return small_copy(thumb.empty() ? jpeg : thumb, THUMB_W);
    }

    // `image` decoded, shrunk to `width` when it is wider.
    static Pixels small_copy(const std::vector<uint8_t>& image, int width)
    {
        Pixels p;
        p.rgba = forwarder_icon::rgba_of(image, p.w, p.h);
        if (p.w > width) {
            const int h = std::max(1, p.h * width / p.w);
            p.rgba = icon_cache::shrink(p.rgba.data(), p.w, p.h, width, h);
            p.w = p.rgba.empty() ? 0 : width;
            p.h = p.rgba.empty() ? 0 : h;
        }
        return p;
    }

    // The one in focus in full, for its "after": one read at a time, the
    // last one asked read next.
    void read_full(const std::string& shot)
    {
        this->full_shot = shot;
        this->full = Pixels{};
        if (this->reading_full) return;
        this->reading_full = true;
        std::weak_ptr<bool> weak = this->alive;
        aurore::async([this, weak, shot]() {
            Pixels p;
            const bool cover = !atlas_covers::name_of_ref(shot).empty();
            p.rgba = forwarder_icon::rgba_of(cover ? atlas_cover_flow::read(shot) : forwarder_flow::shot_bytes(shot), p.w, p.h);
            aurore::sync([this, weak, shot, p]() {
                if (weak.expired()) return;
                this->reading_full = false;
                if (shot != this->full_shot) {
                    this->read_full(this->full_shot);
                    return;
                }
                this->full = p;
                if (this->choices[this->focus].shot == shot) {
                    this->draw_after();
                    if (this->choices[this->focus].file) this->select(this->focus);   // its size, now known
                }
            });
        });
    }
};

void push(Subject subject, std::vector<std::string> shots, const forwarder_flow::IconFilesFound& files,
          std::function<void(const std::string&, int)> done, bool at_covers)
{
    aurore::Application::pushActivity(
        new aurore::Activity(new Sheet(std::move(subject), std::move(shots), files, std::move(done), at_covers)),
        aurore::TransitionAnimation::FADE);
}

}   // namespace

void open(Subject subject, std::vector<std::string> shots, const forwarder_flow::IconFilesFound& files,
          std::function<void(const std::string& picture, int x)> done)
{
    aurore::Logger::debug("Icon picker: opened for {} ({} screenshots, {} pictures of the icons folder)", subject.name, shots.size(),
                          files.paths.size());
    push(std::move(subject), std::move(shots), files, std::move(done), false);
}

void open(const forwarders_logic::Row& row, std::vector<std::string> shots, const forwarder_flow::IconFilesFound& files,
          std::function<void(const std::string& shot, int x)> done)
{
    Subject s;
    s.name = row.name;
    s.title = "playguard/forwarders/icon_title"_i18n;
    s.own_note = "playguard/forwarders/icon_own_note"_i18n;
    s.chosen = row.custom_icon;
    s.picture = row.icon;
    s.x = row.icon_x;
    s.library = true;
    s.covers = true;
    s.suggested = forwarder_library::suggest(row.name, row.nro);
    s.badge = row.pin;
    s.own = [row]() { return forwarder_flow::own_icon(row); };
    open(std::move(s), std::move(shots), files, std::move(done));
}

}   // namespace icon_sheet
