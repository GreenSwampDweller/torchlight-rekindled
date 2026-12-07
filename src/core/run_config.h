// `config.txt`: what a player can switch on beside the game - the port's own
// tools, not the original's settings (those are `save/settings.txt`).
//
//   debug=0   the debug tools: the debug menu, the bestiary, the wardrobe editor,
//             Choose Level, the frame dumps and the two-stick screenshot, and the
//             log. Off, the menus do not offer them at all.
//   logs=0    the log file, on its own (debug=1 turns it on too).
//   fps=0     read, not written: the frame-rate overlay is a mod now (core/mods.h), and this
//             line of a file from before says whether that mod starts on.
//   fps_limit=0   the most frames a second the game draws, 0 for no limit (Android: 60).
//   free_camera=0 read, not written: the free camera is a mod now (core/mods.h), and this line
//                 of a file from before says whether that mod starts on (iOS: 1).
//   workers=1     read, not written: threads beside the game's for its fork-join work
//                 (core/job_pool.h), 0 to 3; `--workers` does the same for one run.
//   mods_menu=1   the mods page before the game (not on iOS, `kModsPage`); 0 skips it and
//                 starts without any mods. The page's "Don't show this menu again" sets it, and
//                 the Android launcher's "Mod menu" switch.
//   second_screen=1   a second display (a two-screen Android handheld) shows the minimap;
//                     0 keeps it off that screen. The launcher's "Map on second screen" switch
//                     (shown on a device with two screens); `--no-second-screen` does the same
//                     for one run.
//
// The desktop builds read four more (a device's screen is its own):
//
//   width=1280, height=720   the window's size, or the screen's in fullscreen
//   fullscreen=0             1: fullscreen at that resolution
//   vsync=1                  0: frames as fast as the machine draws them
//   mouse=0                  1: the PC's mouse and keyboard controls (core/mouse_client.h)
//                            in place of the pad's; `--mouse` does the same for one run
//
// A device makes the file with these defaults where its game files are (the
// Switch's `sdmc:/switch/torchlight/`, the folder the Android launcher was
// pointed at). The desktop reads one in its working directory if there is
// one and makes none: its debug tools stay on, which the verification runs
// rely on.
#pragma once

#include <string>

namespace tl::core {

/// Whether this platform shows the mods page before the game (render/renderer_mods_menu.cpp):
/// every one, iOS included (its touch pad walks the page as a pad does).
inline constexpr bool kModsPage = true;

struct RunConfig {
    bool debug = false;
    bool logs = false;
    bool fps = false;
    /// The desktop's resolution; 0 leaves the build's own (and keeps the lines out of a
    /// new file, as a device's).
    unsigned width = 0;
    unsigned height = 0;
    bool fullscreen = false;
    bool vsync = true;
    unsigned fps_limit = 0;
    /// Worker threads beside the game's; -1 leaves the build's own count.
    int workers = -1;
#if defined(TL_PLATFORM_IOS)
    bool free_camera = true;
#else
    bool free_camera = false;
#endif
    /// Where `kModsPage`: false skips the page and starts with no mods at all.
    bool mods_menu = true;
    /// A second display shows the minimap (nothing changes with one screen).
    bool second_screen = true;
    /// The PC's mouse and keyboard controls in place of the pad's.
    bool mouse = false;
    /// DIVERGENCE (2026-12-04): a pad skill cast at a spot lands on the highlighted foe,
    /// not at a fixed distance ahead, by default; off keeps the console's aim.
    bool aim_at_target = true;
    /// DIVERGENCE (2026-12-07): the D-pad's other layout. In play its up and down are the two skill
    /// sets, its left and right the pet's stance and its trip to town, and it does not walk; on the
    /// inventory its left and right step the tabs and item compare is the right stick's click. Off
    /// keeps the console's layout.
    bool dpad_skill_sets = false;
    /// DIVERGENCE (2026-12-07): a bumper out of the potion it is bound to drinks the next size
    /// carried. Off keeps the console's bumpers, which then do nothing.
    bool bumper_next_potion = false;
};

/// The text a new `config.txt` holds: `defaults` written out, with a line
/// saying what each value does; the resolution's lines only when `defaults`
/// has one (the desktop's).
std::string run_config_text(const RunConfig& defaults);

/// `text`'s values over `defaults`: `key=value` lines, `0` or `1` (anything
/// else non-zero is on), keys and values without regard to case or spaces;
/// `#` starts a comment; unknown keys are passed over.
RunConfig parse_run_config(const std::string& text, const RunConfig& defaults);

/// `text` with `key` set to `value`: its line rewritten in place, or a line
/// added when it has none. Every other line - comments included - is kept.
std::string set_run_config_value(const std::string& text, const std::string& key, bool value);
std::string set_run_config_text(const std::string& text, const std::string& key,
                                const std::string& value);

/// Read `path` over `defaults`; when it is absent and `create` is set, write
/// the defaults there first. The result becomes the run's (run_config()).
RunConfig load_run_config(const std::string& path, const RunConfig& defaults, bool create);

/// Keep one value in the run's file and in run_config(). False when the file
/// cannot be written.
bool save_run_config_value(const std::string& key, bool value);
/// The same for a number (`fps_limit`, `docked_resolution`).
bool save_run_config_number(const std::string& key, unsigned value);

/// The run's values, as load_run_config() left them (the defaults before it).
const RunConfig& run_config();

/// Whether the port's debug tools are offered this run.
inline bool debug_tools() { return run_config().debug; }

}  // namespace tl::core
