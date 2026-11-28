// Skip the intros (cvar svr_skip_intros; issue #12): the game starts at the title screen.
//
// SvR 2009's front end is a chain of scenes run by one sequencer object (*0x82C4E160, made by
// sub_823F54A8, run every frame by sub_823F5520). The current scene's number is at 0x82C4E164,
// and a table at 0x827C5530 has 16 bytes per scene: the function that creates it, the next scene
// when it ends with result 1, the next scene with result 0, and a function run on leaving it. A
// scene whose create function gives no scene is passed over at once (the table's own scene 10
// has none). From launch:
//
//   0  start-up                                   sub_824076E8
//   1  system checks, 10 frames                   sub_82407408   (-> 11 instead of 3 when a
//                                                                    status the title screen also
//                                                                    checks is set, *0x82C4E1E0;
//                                                                    11-13 lead to 6)
//   3  legal screen (MENU/LEGL or MENU/LGLP)      sub_82406BE8   also queues six packs: MENU/FNT2,
//                                                                    SDB/0000, SCRL/LTIT, CHAR/DAT,
//                                                                    CHAR/PRO, BATL/SAVE
//   4  logos: movies\logo.bik (20 s, sound 1000)  sub_82406398
//   6  title screen, "Press START", title.bik     sub_82405FB8
//   7  -> 8, what follows START (the profile and save loading) -> 9, the main menu. (7 -> 10, the
//      attract-mode demo match, when the title screen times out after 30 s.)
//
// Measured on the port at 60 fps: the legal screen is up from 3.7 s to 8.8 s (it stays 300 frames
// even though its packs were loaded at 3.4 s), the logos play until 29.5 s, and the title screen
// takes START from 30.2 s. With the skip, the title screen is up about 5 s after launch.
//
//   - the legal screen (sub_82406708) treats its 300-frame minimum as reached. It still waits for
//     what it always waits for before it fades out: the loader queue to be empty (sub_824412A0)
//     and the sound system (sub_8241DD20), so every pack it queued is in before the title screen.
//   - the logo scene isn't created (sub_82406398 gives no scene), so the sequencer goes straight on
//     to the title screen. The scene only plays and draws logo.bik with its sound; nothing in it is
//     needed later (the 1 -> 11 path above reaches the title screen without it too).
//
// The title screen stays: the START pressed there is the player's. The game keeps the controller
// that pressed it as player 1, and loads the profile and save from it. Loading and saves are
// untouched.

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc.h>

#include <atomic>
#include <cstdint>

REXCVAR_DEFINE_BOOL(svr_skip_intros, false, "Game",
                    "Skip the legal screen and the logo movie at startup: the game starts at the "
                    "title screen (Press START)");

namespace {
constexpr int32_t kLegalFrames = 300;  // sub_82406708: cmpwi r11,300
std::atomic<bool> g_legal_logged{false};
}  // namespace

// The legal screen's shown state (sub_82406708) at 0x82406720: r11 = frames shown so far.
void SvrSkipIntrosLegalHook(PPCRegister& r11) {
  if (!REXCVAR_GET(svr_skip_intros) || r11.s32 > kLegalFrames)
    return;
  if (!g_legal_logged.exchange(true))
    REXLOG_INFO("Skip intros: legal screen shortened (frame {} of {}); it leaves once loading is done",
                r11.s32, kLegalFrames);
  r11.u64 = kLegalFrames + 1;
}

// The logo scene's create function (sub_82406398) entry: true returns r3 = 0, no scene.
bool SvrSkipIntrosLogoHook(PPCRegister& r3) {
  if (!REXCVAR_GET(svr_skip_intros))
    return false;
  REXLOG_INFO("Skip intros: logos (movies\\logo.bik) skipped, on to the title screen");
  r3.u64 = 0;
  return true;
}
