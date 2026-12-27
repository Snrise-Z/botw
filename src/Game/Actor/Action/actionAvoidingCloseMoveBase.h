#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class AwarenessSource;
}

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class AvoidingCloseMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AvoidingCloseMoveBase, ksys::act::ai::Action)
public:
    explicit AvoidingCloseMoveBase(const InitArg& arg);
    ~AvoidingCloseMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void calcAvoidNearbyActorsOffset(sead::Vector3f* offset);
    virtual ksys::act::AwarenessSource* getNearbyActor(s32 index) const;
    virtual bool isIgnoredNearbyActor(ksys::act::AwarenessSource* source) const;
    /// Returns the configured movement speed.
    virtual f32 getSpeed() const;
    /// Applies the rotation matrix @a mtx to the actor's character controller.
    virtual void applyRotationToCharacterController(sead::Matrix34f* mtx);
    /// Moves the actor's character controller towards its target with @a cc for an actor that is
    /// @a target_dist units away from its target, in the direction @a dir. Returns whether the
    /// actor keeps moving.
    virtual bool moveCharacterController(f32 target_dist, ksys::phys::CharacterController* cc,
                                         const sead::Vector3f& dir);
    /// Returns 0 for a hit, 2 if the nav query reached its endpoint, and 1 otherwise.
    virtual s32 checkNavMeshAhead(f32 speed);
    /// Returns whether the actor is facing uphill.
    virtual bool isFacingUphill();

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const float* mFinRadius_s{};
    // static_param at offset 0x40
    const float* mFinRotate_s{};
    // static_param at offset 0x48
    const float* mBaseRotRatio_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};

    /* 0x58 */ sead::Vector3f mAvoidanceOffset;
    /* 0x64 */ sead::Matrix33f mRotationMtx;
    /* 0x88 */ f32 mRotationSpeed{};
    /* 0x8c */ ksys::Timer mBlockedTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(AvoidingCloseMoveBase, 0x98);

}  // namespace uking::action
