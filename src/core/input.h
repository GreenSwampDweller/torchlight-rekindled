// The per-frame input snapshot, and the platform's way of producing one:
// polled, a plain struct, because libnx hands out the pad's state once a frame
// and the desktop is read the same way.
//
// Everything here is a pad, as on the console: the left stick puts a
// destination ahead and routes to it, the target selector
// decides what the face buttons act, the right stick zooms,
// and every menu is walked with the D-pad. The desktop reads
// an XInput pad, or a keyboard laid out like one.
#pragma once

#include <cstdint>
#include <string>

namespace tl::core {

/// The PC's keys that open and close things (`CGameUI::handleKeyPresses`),
/// by their default bindings: read only under the mouse controls, as bits of
/// `InputState::pc_keys`.
namespace pc_key {
inline constexpr std::uint32_t kStats = 1U << 0;       ///< `KEYMAP_STATS`, C
inline constexpr std::uint32_t kSkills = 1U << 1;      ///< `KEYMAP_SKILLS`, S
inline constexpr std::uint32_t kQuests = 1U << 2;      ///< `KEYMAP_QUESTS`, Q
inline constexpr std::uint32_t kJournal = 1U << 3;     ///< `KEYMAP_JOURNAL`, J
inline constexpr std::uint32_t kPet = 1U << 4;         ///< `KEYMAP_PET`, P
inline constexpr std::uint32_t kWeaponSet = 1U << 5;   ///< `KEYMAP_WEAPONSET`, W
inline constexpr std::uint32_t kAutomap = 1U << 6;     ///< `KEYMAP_AUTOMAP`, A
inline constexpr std::uint32_t kCloseAll = 1U << 7;    ///< `KEYMAP_CLOSEALL`, Space
inline constexpr std::uint32_t kZoomIn = 1U << 8;      ///< `KEYMAP_ZOOMIN`, =
inline constexpr std::uint32_t kZoomOut = 1U << 9;     ///< `KEYMAP_ZOOMOUT`, -
inline constexpr std::uint32_t kShowItems = 1U << 10;  ///< `KEYMAP_SHOWITEMS`, Alt
inline constexpr std::uint32_t kInventory = 1U << 11;  ///< `KEYMAP_INVENTORY`, I
}  // namespace pc_key

/// What the player is asking for this frame.
///
/// The move axes are screen-relative and already deadzoned and clamped to the
/// unit disc, so a diagonal is not faster than a cardinal - the classic bug of
/// summing two normalised axes. `move_y` is positive *away* from the viewer,
/// matching the direction the camera looks.
struct InputState {
    float move_x = 0.0f;
    float move_y = 0.0f;

    /// The right stick's vertical deflection, -1 to 1 after the console's
    /// deadzone (`kRightStickDeadzone`), up positive. It only
    /// zooms the camera (`zoom_dolly()`).
    float zoom = 0.0f;
    /// Direct dolly delta from a pinch gesture; spreading fingers is negative (zoom in).
    float zoom_delta = 0.0f;
    /// Independent camera pitch axis, positive up. iOS uses right-stick vertical here.
    float camera_pitch = 0.0f;

    /// The sticks alone, without the D-pad folded in: the left stick's two
    /// axes (up positive) and the right stick's horizontal one, deadzoned like
    /// the rest. The skill screen needs the difference - its handler
    /// moves its cursor on the eight stick directions
    /// (button codes 17-24) and gives the D-pad's up and down to the two skill
    /// sets. On a desktop keyboard the movement keys count as the left stick.
    float stick_x = 0.0f;
    float stick_y = 0.0f;
    /// The D-pad's left and right alone, -1 and +1: the housing screens'
    /// button codes 3 and 4, which an item tray gives to item compare.
    /// On a desktop keyboard, C.
    float dpad_x = 0.0f;
    /// PORT: the D-pad's four buttons as they are, from a pad alone (no key stands in for
    /// them): what `dpad_skill_sets` gives other jobs than the console's.
    bool dpad_up = false;
    bool dpad_down = false;
    bool dpad_left = false;
    bool dpad_right = false;
    float look_x = 0.0f;

    /// A: interact, confirm, move a line of dialogue on early. Space or Enter on
    /// a desktop keyboard.
    bool confirm = false;

    /// Attack: X on the console (`howto_xenon.layout`: X = Attack, A = Interact;
    /// buttons 7 and 5). Held, the character stands, aims with
    /// the stick and swings in place at whatever is in front
    /// (`core/attack_button.h`).
    bool attack = false;

    /// Skip the cutscene (`Skip Cutscene`): B on the console, Backspace on the
    /// desktop. Not Escape, which quits.
    bool skip = false;

    /// The player asked to stop playing: Plus on the console, Escape on the
    /// desktop. The window closing is handled separately, by the run loop.
    bool quit = false;

    /// The player asked to toggle inventory: Minus on the console, 'I' / Tab / '-' on
    /// the desktop.
    bool inventory = false;

    /// The housing screen's ring, Quest / Inventory / Stats: LT / RT
    /// (`mastermenu_xenon.layout`'s `lefttrigger`/`righttrigger` hints).
    bool menu_prev = false;
    bool menu_next = false;

    /// The inventory screen's six item-category filters: LB / RB
    /// (`inventorymenu_xenon.layout`'s `leftbumper`/`rightbumper` hints).
    bool tab_prev = false;
    bool tab_next = false;

    /// Secondary action: Y button on controller ('Y' on keyboard, e.g. remove stat point)
    bool action_y = false;

    /// Minimap / Automap toggle: 'M' on desktop; Right Stick Click (R3) on Switch
    bool map_toggle = false;

    /// PORT: the frame-rate overlay's toggle, kept in config.txt (core/run_config.h):
    /// Left Stick Click (L3), 'F' on desktop. The console's controls page names the
    /// right stick only (`howto_xenon.layout`'s `rstick`); L3 is the port's to give.
    bool fps_toggle = false;

    /// Automap zoom: '+' / ']' zoom in, '-' / '[' zoom out
    bool map_zoom_in = false;
    bool map_zoom_out = false;

    /// Send the pet to town with its bag: 'P' on the desktop, the D-pad's Down
    /// on the console (`CGameUI::togglePet`, `handle_TogglePet`). The
    /// original's toggle also calls a pet back; this only sends.
    bool pet_town = false;

    /// Step the pet's stance (Aggressive, Defensive, Passive): 'O' on the
    /// desktop, the D-pad's Up on the console - one button for the tray of
    /// three a pad cannot point at.
    bool pet_stance = false;

    /// DIVERGENCE (desktop keyboard): the PC's 'K' straight to the skills tab, which the
    /// console reaches only by stepping the master menu's ring.
    bool skills = false;

    /// DIVERGENCE (desktop keyboard): '1'..'4', the hotbar's four skill slots as they sit on the
    /// screen from left to right - Y, LT, RT, B. Not read under the mouse controls, whose own
    /// number keys are `slot_keys`.
    bool hotbar_key[4] = {false, false, false, false};

    /// The PC's pointer, read only under the mouse controls (`mouse_controls()`): whether
    /// there is one over the game's view, where (0 to 1 across and down the view), and
    /// its two buttons.
    bool pointer = false;
    float pointer_x = 0.5f;
    float pointer_y = 0.5f;
    bool pointer_left = false;
    bool pointer_right = false;
    bool pointer_middle = false;
    /// The wheel turned since the last poll, in Windows' units (120 a notch, away from
    /// the player positive).
    int pointer_wheel = 0;
    /// The hold-position key (`KEYMAP_HOLDPOS`): Shift.
    bool hold_position = false;
    /// Ctrl: with a left click on a hotbar slot, empties it.
    bool control = false;
    /// The hotbar's ten keys, 1 to 9 and 0, as bits 0 to 9.
    std::uint16_t slot_keys = 0;
    /// The PC's other keys held (`pc_key`).
    std::uint32_t pc_keys = 0;

    /// Magnitude of the stick, 0 to 1. Torchlight's units author both a
    /// WALKINGSPEED and a RUNNINGSPEED, so a partly-pushed stick has somewhere
    /// meaningful to sit.
    float magnitude() const;

    bool moving() const;
};

/// Whether the game is played with the PC's mouse and keyboard (`core/mouse_client.h`)
/// in place of the pad: `config.txt`'s `mouse=1`, or `--mouse`. Off, nothing reads the
/// pointer and the pad's path is the console's.
void set_mouse_controls(bool on);
bool mouse_controls();

/// Read the current state of whatever the platform has. Call once per frame,
/// after pump_events().
///
/// While a pad script is running (`set_pad_script`) this returns the script's
/// frame instead of the platform's, on both targets.
InputState poll_input();

/// Whether L3 (`fps_toggle`) was pressed since the last call: once per press,
/// whichever screen polled the pad. The FPS overlay takes it.
bool take_fps_toggle();

/// The platform's own pad, with no script in the way. Each target defines it
/// in `platform/<target>/platform_input.cpp`.
InputState poll_platform_input();

/// Drive `poll_input()` from a script rather than a pad, for verification: a
/// comma-separated list of presses - `up`, `down`, `left`, `right` (the left
/// stick), `dup`, `ddown`, `a`, `b`, `x`, `y`, `start`, `back`, `lt`, `rt`,
/// `lb`, `rb`, `rs_up`, `rs_down` and `wait` - each held a few frames and
/// released a few more. `text=<words>` queues an answer for the next
/// `text_entry()`; `type=<chars>` types them into the window when the script
/// reaches it (`take_typed_text`); `shot=<png>` saves the next frame drawn.
/// The pointer: `mouse=<x>:<y>` puts it there (0 to 1 across and down the view) and
/// it stays; `mouse_on=<unit>` keeps it on that unit (`scripted_pointer_unit`); `lmb` and `rmb` click; `lmb_down`, `lmb_up`, `rmb_down`, `rmb_up`,
/// `shift_down`, `shift_up`, `ctrl_down` and `ctrl_up` hold and let go across steps; `key1` to `key0`
/// press a hotbar key; `wheel=<units>` turns the wheel once and `mmb` clicks the middle
/// button; `pc_stats`, `pc_skills`, `pc_quests`, `pc_inventory`, `pc_pet`, `pc_automap`, `pc_closeall`, `pc_weaponset`,
/// `pc_zoomin` and `pc_zoomout` press one of the PC's keys. `<press> x<N>` repeats a press N times. Empty stops it.
void set_pad_script(const std::string& script);

/// The unit a pad script's `mouse_on=<unit>` keeps the pointer on, or empty: the game
/// puts the pointer where that unit is drawn.
const std::string& scripted_pointer_unit();

/// Whether a pad script is still running.
bool pad_script_running();

/// The next `text=` answer the script queued, if any.
bool take_scripted_text(std::string& text);

/// A `shot=<png>` step the script has reached, if any: the run loop that
/// polled this frame writes what it just drew to that file. Taken once.
bool take_scripted_shot(std::string& png);

/// Ask the loop that is running to save its next frame to `png`, exactly as a
/// pad script's `shot=` does. The console's own way to show what it draws: both
/// sticks clicked together save `shot_<n>.png` beside the log.
void queue_frame_shot(const std::string& png);

/// Ask the player for a line of text on the platform's own keyboard, the way
/// `CNewGameMenu` asks for the two names with `XamShowKeyboardUI`:
/// a title, a line of guidance, what is there already, and
/// at most `max_chars` characters. Blocks until the keyboard closes.
///
/// False when the player cancelled or the platform has no keyboard to show;
/// `text` is then left as it was. The Switch opens its software keyboard
/// applet, Android and iOS the system keyboard in a dialog; the desktop has no
/// such thing and answers only from a pad script (`typing_in_window` instead).
bool text_entry(const std::string& title, const std::string& guide, std::string& text,
                unsigned max_chars);

/// Whether a line is typed into the game's own window instead: a real keyboard
/// and no system one to open (the desktop). The screen then calls
/// `set_typing(true)` and takes the keys with `take_typed_text()`.
bool typing_in_window();

/// What the platform's keyboard typed since the last call, as UTF-8; `\b` is
/// Backspace, `\r` Enter and `\x1b` Escape. Empty on a platform without keys.
std::string take_platform_typed_text();

/// While true a line is being typed: the keyboard stops standing in for the
/// pad, and stays out of it after until every key is up. Off by default.
void set_typing(bool on);
bool typing();

/// The keys typed since the last call (`take_platform_typed_text`), with a pad
/// script's `type=<chars>` steps in front.
std::string take_typed_text();

/// The desktop only: the game's window, as OGRE's `WINDOW` attribute gives it
/// (an X11 `Window`, a Win32 `HWND`), so the keys are read only while it has
/// the focus and a line can be typed into it.
void set_input_window(std::uintptr_t window);

/// A fixed, deterministic stick script, for verifying movement without a
/// person holding a controller: a square - forward, right, back, left, 1.5
/// seconds each - which returns to where it started in open ground and does not
/// when something is in the way.
InputState scripted_walk(float elapsed_seconds);

}  // namespace tl::core
