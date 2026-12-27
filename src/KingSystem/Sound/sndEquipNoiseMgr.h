#pragma once

#include <heap/seadDisposer.h>

namespace ksys::snd {

/// Manages the SLink effects that play the sounds the player's equipment makes (armor, shields,
/// bows, ...). The class also owns a pool of pending equipment noises.
///
/// Only the part needed by already decompiled code is modelled. The original name of the class
/// has not been identified yet; it is named after the equipment noise subsystem it belongs to
/// (see the "EquipNoise_Call" event it emits and the EquipNoise classes).
class EquipNoiseMgr {
    SEAD_SINGLETON_DISPOSER(EquipNoiseMgr)

    EquipNoiseMgr() = default;

public:
    void emitLeftFootNoise(f32 intensity);
    void emitRightFootNoise(f32 intensity);
    void emitEquipmentNoise(const s32& speed_level);

    /// Sets whether the player has their weapon drawn. The weapon effects are marked as dirty so
    /// that they are updated on the next frame.
    void setIsWeaponDrawn(bool is_drawn);
};

}  // namespace ksys::snd
