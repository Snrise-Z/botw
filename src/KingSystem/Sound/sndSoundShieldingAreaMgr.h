#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {
namespace act {
class Actor;
}

namespace snd {

class SoundShieldingArea;

/// Manages the sound shielding areas of the sound system.
class SoundShieldingAreaMgr {
public:
    /// Returns the sound shielding area with the given map object hash id, creating it if it does
    /// not exist yet.
    SoundShieldingArea* getArea(u32 hash_id);
    /// Removes the given sound shielding area.
    void removeArea(SoundShieldingArea* area);
    /// Returns the volume scale (1 - fade level) of the area @a actor is inside, or -1 if the actor
    /// is not shielded by any active area.
    f32 getVolumeScaleForActor(const act::Actor* actor) const;

    // 0x00: bookkeeping of the areas that have been created so far. Not accessed by the
    // decompiled code.
    u8 _0[0x4a70];
    // 0x4a70: unknown counter.
    u16 mState{};
    // 0x4a72: set when chemical wind must be shielded.
    u16 mChemicalWindState{};
    // 0x4a74: unknown.
    u8 _4a74[0x4a78 - 0x4a74];
};
KSYS_CHECK_SIZE_NX150(SoundShieldingAreaMgr, 0x4a78);

}  // namespace snd
}  // namespace ksys
