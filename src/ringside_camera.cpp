// The ringside camera (cvar svr_classic_ringside; issue #10).
//
// SvR 2009 has two cameras for a match. The normal one (updated by sub_8219B940) is the wide view
// of SvR 2007 and 2008, in the ring and outside it, with the same distances, angles and limits as
// in 2008. The other (sub_821A5908, kept at *0x82821D14) is new in 2009. sub_82199EB8 allows it
// when the match is set up, only for some match types, which is why Hell in a Cell and Extreme
// Rules never have it. Where it is allowed it is asked first, every frame, and it has two views:
//
//   in the ring   follows everyone, with 2009's own framing
//   at ringside   while the player is outside: one of four fixed spots at the corners of the ring
//                 (0x827A3FD0), zoomed in on the player (field of view 30, where the ring has 17
//                 from much further away)
//
// At 0x821A5BA4 it has worked out which one (r29 = 1 in the ring, 0 at ringside). With the option
// on, ringside leaves through its own "I have no view" exit (0x821A5960), and sub_8219B940 goes on
// with the normal camera, as it does in the match types without the close-up. In the ring nothing
// changes.
//
// The hook also keeps the two cameras in step, so nothing jumps when the player goes back in or
// the option is switched in the middle of a match.

#include <cstdint>

#include <rex/cvar.h>
#include <rex/ppc.h>

#include "reblue/core/memory_helpers.h"

REXCVAR_DEFINE_BOOL(svr_classic_ringside, false, "Game",
                    "Outside the ring, keep the wide camera of SvR 2007 and 2008 instead of SvR "
                    "2009's close-up");

namespace {
using bd::mem::load;
using bd::mem::store;

// The 2009 camera (r31).
constexpr uint32_t kEye = 0x90, kTarget = 0xA0;  // the ring view's
constexpr uint32_t kCorner = 0xBC;               // ringside spot, -1 = in the ring
constexpr uint32_t kCornerBlend = 0xE4;          // float, the move to that spot
// The normal camera.
constexpr uint32_t kNormalTarget = 0xD0, kNormalEye = 0xE0;

constexpr uint32_t kCameraManager = 0x82837844;  // +0x234 the cameras, +0x238 how many, +0x23C current
constexpr uint32_t kCameraYaw = 0x828256A8;      // float, both cameras use it
constexpr uint32_t kYawAlongRing = 0x3FC90FDB;   // 1.5708, what the ring view starts from
constexpr uint32_t kArena = 0x827EE1B0;          // +0x1D8: a switch for each part of the arena

void CopyVector(uint32_t to, uint32_t from) {
  for (uint32_t i = 0; i < 16; i += 4)
    store<uint32_t>(to + i, load<uint32_t>(from + i));
}
}  // namespace

// True: the 2009 camera has no view this frame.
bool SvrRingsideCameraHook(PPCRegister& r29, PPCRegister& r31) {
  if (r29.u32 != 0 || !REXCVAR_GET(svr_classic_ringside))
    return false;
  const uint32_t camera = r31.u32;

  // What the ring view does when it follows a close-up: the option was switched on during one.
  if (load<uint32_t>(camera + kCorner) != 0xFFFFFFFF || load<uint32_t>(camera + kCornerBlend) != 0) {
    store<uint32_t>(camera + kCorner, 0xFFFFFFFF);
    store<uint32_t>(camera + kCornerBlend, 0);
    store<uint32_t>(kCameraYaw, kYawAlongRing);
  }
  // The arena as the ring view shows it (the close-up hides parts 3 and 5 and shows part 0).
  if (const uint32_t arena = load<uint32_t>(kArena)) {
    store<uint32_t>(arena + 0x1D8, 0);
    store<uint32_t>(arena + 0x1D8 + 3 * 4, 1);
    store<uint32_t>(arena + 0x1D8 + 5 * 4, 1);
  }
  // Back in the ring, the ring view moves on from where the normal camera is now.
  const uint32_t manager = load<uint32_t>(kCameraManager);
  const uint32_t current = manager ? load<uint32_t>(manager + 0x23C) : 0;
  if (manager && current < load<uint32_t>(manager + 0x238)) {
    if (const uint32_t normal = load<uint32_t>(load<uint32_t>(manager + 0x234) + current * 4)) {
      CopyVector(camera + kEye, normal + kNormalEye);
      CopyVector(camera + kTarget, normal + kNormalTarget);
    }
  }
  return true;
}
