#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Damage/actPlayerDamageStatus.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::act {

/// Concrete player actor. Only the members needed by already decompiled code are declared.
class Player : public PlayerBase {
public:
    /// The player's ride information. Only the parts needed by already decompiled code are
    /// declared.
    class RideInfo : public FootRotationRideInfo {
        SEAD_RTTI_OVERRIDE(RideInfo, FootRotationRideInfo)
    public:
    };

    void initResidentActors();

    /// Applies the given per-frame velocity to the player's character controller.
    void applyAnimDrivenVelocityToCharController(const sead::Vector3f& velocity);

    /// Plays the animation sequence @a name, blending in over @a blend.
    /// When @a force is false the sequence is only played if it is not already the current one.
    void switchToAnimSequenceMaybe(const char* name, bool force, f32 blend);

    /// Puts away the equipment the player is currently holding.
    void putAwayCurrentEquipment(bool x, bool y);

    /// Rotates the player towards the yaw index @a yaw_idx, blending in over @a blend.
    /// Returns whether the player is now facing the target yaw.
    bool setYawMtx(const s32* yaw_idx, f32 blend, s32 min_step, s32 max_step);

    /// Applies the ordinary per-frame player movement/state updates.
    void actionCommon();

    /// Sets the player's facing direction from an angle index.
    void setFacingYawIdx(const u32* yaw_idx);

    /// @return whether the player currently has a shield equipped.
    bool isShieldEquippedImpl();
    /// Makes the equipped shield visible on the player's model.
    void drawShield();

    /// The player's ragdoll and board physics container.
    PlayerRagdollPhysics* mRagdoll = nullptr;  // 0x1870

    u8 _1878[0x1b18 - 0x1878];  // 0x1878

    /// The player's orientation basis matrix; its third column is the direction the player faces.
    sead::Matrix34f mBasis;  // 0x1b18

    u8 _1b48[0x207f - 0x1b48];  // 0x1b48

    /// Set while the player is swimming up a waterfall.
    bool mWaterFallActive;  // 0x207f

    u8 _2080[0x20bc - 0x2080];  // 0x2080

    /// Speed the player climbs a waterfall at.
    ksys::VFRValue mWaterFallClimbSpeed;  // 0x20bc

    u8 _20c8[0x20f0 - 0x20c8];  // 0x20c8

    /// Distance to the end of the waterfall at which the climb ends.
    f32 mWaterFallEndDistance;  // 0x20f0

    u8 _20f4[0x2550 - 0x20f4];  // 0x20f4

    PlayerDamageStatus mDamageStatus;  // 0x2550

    u8 _2570[0x2c38 - 0x2570];  // 0x2570 (contains the un-modelled ride information)

    /// Link to the sand seal board the player is standing on while wakeboarding.
    ksys::act::BaseProcLink mWakeBoardLink;  // 0x2c38
};

}  // namespace uking::act
