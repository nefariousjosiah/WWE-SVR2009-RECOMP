// The Vibration option is kept (issue #22).
//
// The game's options, Vibration included, are in the save: one byte a player at options + 0x1C36D.
// But on the Xbox 360 vibration is the profile's setting, so the game asks the profile for it at
// start-up (XPROFILE_OPTION_CONTROLLER_VIBRATION), and when the save has loaded it puts the
// profile's answer over the save's (sub_824A8CF0, state 18, the loop at 0x824A9664). Here there is
// no dashboard to set the profile's in: it always says on, so turning Vibration off never lasted.
//
// That loop takes the profile's answer in r27, gets the options with sub_823EDC30, and stores r27
// as player r30's byte. Giving it the byte the save has makes the store change nothing. Without a
// save the profile's "on" still stands, as before.
//
// The hook runs right after that call (config/default.toml), so r3 is the options.

#include <cstdint>

#include <rex/logging.h>
#include <rex/ppc.h>

#include "reblue/core/memory_helpers.h"

namespace {
constexpr uint32_t kVibration = 0x1C36D;  // one byte a player, 0 = off
constexpr uint32_t kPlayers = 4;
}  // namespace

void SvrKeepVibrationHook(PPCRegister& r3, PPCRegister& r27, PPCRegister& r30) {
  if (r30.u32 >= kPlayers)
    return;
  const uint8_t saved = bd::mem::load<uint8_t>(r3.u32 + r30.u32 + kVibration);
  if (saved > 1)  // not an on/off: leave it to the game
    return;
  if (saved != r27.u8)
    REXLOG_INFO("Vibration: player {} keeps the saved setting ({})", r30.u32 + 1, saved ? "on" : "off");
  r27.u64 = saved;
}
