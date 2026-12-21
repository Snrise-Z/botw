#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class MetalObjectBuried : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MetalObjectBuried, ksys::act::ai::Ai)
public:
    explicit MetalObjectBuried(const InitArg& arg);
    ~MetalObjectBuried() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Disables the actor's collisions, freezes its main rigid body and switches to the
    /// underground child.
    void disableCollisionAndChangeToUndergroundChild();
    /// Casts a ray from the actor towards @a target (scaled by @a scale) to find the ground the
    /// object is buried in. @a hit_position, @a hit_normal and @a distance may be null.
    bool raycastGroundTowardTarget(float scale, sead::Vector3f* hit_position,
                                   sead::Vector3f* hit_normal, float* distance,
                                   const sead::Vector3f& target);

    // static_param at offset 0x38
    const float* mPullOutSpeed_s{};
    // static_param at offset 0x40
    const float* mCheckGroundRadiusScale_s{};
    // static_param at offset 0x48
    const bool* mIsIgnoreResistanceArea_s{};
    // static_param at offset 0x50
    const bool* mIsCheckGrabYPosFix_s{};
    // static_param at offset 0x58
    const bool* mIsCheckSelfY_s{};
    // map_unit_param at offset 0x60
    const bool* mIsInGround_m{};
    // map_unit_param at offset 0x68
    const bool* mEnableRevival_m{};

    /// Whether the "DigOut" effect should no longer be emitted (it has been emitted, or the object
    /// started above ground).
    /* 0x70 */ bool mHasEmittedDigOutEffect{};
    /// Whether a pull-out direction has been acquired and the object is being pulled out.
    /* 0x71 */ bool mIsPullingOut{};
    /// Whether the object is above ground (rather than buried).
    /* 0x72 */ bool mIsAboveGround{};
    /// The radius of the object's bounding box; 0 until its physics has been inspected.
    /* 0x74 */ float mBodyRadius{};
    /* 0x78 */ sead::Vector3f mTargetPos{0.0f, 0.0f, 0.0f};
    /* 0x84 */ sead::Vector3f mPullOutDir{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(MetalObjectBuried, 0x90);

}  // namespace uking::ai
