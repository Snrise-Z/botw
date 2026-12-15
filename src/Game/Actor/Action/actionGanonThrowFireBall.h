#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class GanonThrowFireBall : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GanonThrowFireBall, ksys::act::ai::Action)
public:
    explicit GanonThrowFireBall(const InitArg& arg);
    ~GanonThrowFireBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;

    /// Returns the name of the parts actor to spawn for the ball thrown at @a index.
    virtual const sead::SafeString& getBallActorName(s32 index) const;
    /// Writes the spawn offset for the ball thrown at @a index to @a out.
    virtual void getBallSpawnOffset(sead::Vector3f* out, s32 index) const;

protected:
    void calc_() override;

    /// Spawns the ball parts actor of @a index at the "Weapon_L" bone.
    void placePartsActorAtWeaponL(s32 index);
    /// Hands the spawned ball parts actor of @a index its target and initial velocity.
    void throwBall(s32 index);

    // static_param at offset 0x20
    const float* mInitVelocity_s{};
    // static_param at offset 0x28
    const float* mFireBallScale_s{};
    // static_param at offset 0x30
    const float* mBallAppearOffset_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x48
    sead::SafeString mThrowPartsName_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x60
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x68: copy of the "TargetPos" dynamic param; sent as the throw message's payload
    sead::Vector3f mTargetPos;
    // 0x74: alignment padding that keeps mTargetActor at 0x80; never read or written
    u8 _74[0xc];
    // 0x80: copy of the "TargetActor" dynamic param
    ksys::act::BaseProcLink mTargetActor;
    // 0x90: copy of the "InitVelocity" static param
    float mInitVelocity = 0;
    // 0x98: name of the parts actor that is thrown
    sead::FixedSafeString<32> mBallActorName;
};

KSYS_CHECK_SIZE_NX150(GanonThrowFireBall, 0xd0);

}  // namespace uking::action
