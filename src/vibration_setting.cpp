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

#include <cstdint>

#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/types.h>

namespace {
constexpr uint32_t kAfterLoad = 0x824A966C;  // where sub_823EDC30 returns to in that loop
constexpr uint32_t kVibration = 0x1C36D;     // one byte a player, 0 = off
constexpr uint32_t kPlayers = 4;
}  // namespace

REX_EXTERN(__imp__sub_823EDC30);
REX_HOOK_RAW(sub_823EDC30) {
  const uint32_t from = uint32_t(ctx.lr);
  __imp__sub_823EDC30(ctx, base);
  if (from != kAfterLoad || ctx.r30.u32 >= kPlayers)
    return;
  const uint8_t saved = *(base + ctx.r3.u32 + ctx.r30.u32 + kVibration);
  if (saved > 1)  // not an on/off: leave it to the game
    return;
  if (saved != ctx.r27.u8)
    REXLOG_INFO("Vibration: player {} keeps the saved setting ({})", ctx.r30.u32 + 1, saved ? "on" : "off");
  ctx.r27.u64 = saved;
}
