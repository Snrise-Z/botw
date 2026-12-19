#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SiteBossShootNormalArrowRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossShootNormalArrowRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossShootNormalArrowRoot(const InitArg& arg);
    ~SiteBossShootNormalArrowRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // The virtual functions this class adds to the vtable, in declaration order. None of them
    // have been decompiled yet; the declarations are only here so that the vtable layout of the
    // derived classes is preserved.
    virtual bool isHoldTimeOver();
    virtual void changeToChildDeviceShoot();
    virtual void changeToHold(bool is_start, f32 hold_time);
    virtual void changeToShootArrow();
    virtual void changeToAvoid(bool is_avoid, s32 avoid_count);
    virtual void onStartHold();
    virtual void onHoldTimerEnd();
    virtual void onShootArrow();
    virtual void onAllArrowsShotMaybe();
    virtual bool canContinueShooting();
    virtual s32 getAtAttr();
    virtual void getTargetPos(sead::Vector3f* pos);
    virtual void getShootTargetPos(sead::Vector3f* pos);
    virtual bool hasChildDevice();
    virtual bool isAllArrowsShot();
    virtual void rotateTowardsTarget(const sead::Vector3f& target_pos);
    virtual void registerCreatedArrow(ksys::act::Actor* actor, s32 index);
    /// Returns a constant offset vector. Neither this class's vector nor the zero vector the
    /// reflect arrow AI returns is read by any decompiled function, so the purpose is not known.
    virtual const sead::Vector3f* getArrowPosOffset();
    virtual void createArrow(s32 index);

    // static_param at offset 0x38
    const int* mArrowNum_s{};
    // static_param at offset 0x40
    const int* mAtMinDamage_s{};
    // static_param at offset 0x48
    const int* mAttackPower_s{};
    // static_param at offset 0x50
    const int* mAddAttackPower_s{};
    // static_param at offset 0x58
    const int* mAvoidCountMax_s{};
    // static_param at offset 0x60
    const int* mSeqAvoidRate_s{};
    // static_param at offset 0x68
    const int* mUpDownAvoidRate_s{};
    // static_param at offset 0x70
    const float* mHoldTime_s{};
    // static_param at offset 0x78
    const float* mInitHoldTime_s{};
    // static_param at offset 0x80
    const float* mAvoidLifeRate_s{};
    // static_param at offset 0x88
    const float* mAvoidAngle_s{};
    // static_param at offset 0x90
    const float* mAvoidDist_s{};
    // static_param at offset 0x98
    const float* mAvoidDistRand_s{};
    // static_param at offset 0xa0
    const float* mAvoidWaitCount_s{};
    // static_param at offset 0xa8
    const float* mAvoidWaitCountRand_s{};
    // static_param at offset 0xb0
    const float* mKeepDistance_s{};
    // static_param at offset 0xb8
    const float* mTrigEventAtHold_s{};
    // static_param at offset 0xc0
    const float* mSpineControlOffsetAngleLR_s{};
    // static_param at offset 0xc8
    const float* mSpineControlOffsetAngleUD_s{};
    // static_param at offset 0xd0
    const bool* mIsFinishAtNoDevice_s{};
    // static_param at offset 0xd8
    const bool* mIsIgnoreCancelAttack_s{};
    // static_param at offset 0xe0
    const bool* mIsKeepDistance_s{};
    // static_param at offset 0xe8
    sead::SafeString mArrowName_s{};
    // static_param at offset 0xf8
    const sead::Vector3f* mChaseDist_s{};
    // static_param at offset 0x100
    const sead::Vector3f* mChaseDistOffset_s{};
    // static_param at offset 0x108
    const sead::Vector3f* mReflectOffset_s{};
    // dynamic_param at offset 0x110
    bool* mIsCancelAttack_d{};
    // dynamic_param at offset 0x118
    sead::Vector3f* mTargetPos_d{};

    /// How much time is left until the hold ends.
    // 0x120
    ksys::Timer mHoldTimer;
    /// Triggers the event that is configured with the TrigEventAtHold parameter while holding.
    // 0x12c
    ksys::Timer mTrigEventAtHoldTimer;
    /// Counts down the wait time that is rolled from the AvoidWaitCount parameters in calc_.
    // 0x138
    ksys::Timer mAvoidWaitTimer;
    /// The index of the arrow that is currently being shot. It is reset on entry and incremented
    /// after every shot.
    // 0x144
    u32 mArrowIndex{};
    /// Zeroed on entry together with mIsAvoid; not read by any decompiled function yet.
    // 0x148
    bool _148{};
    /// Whether the last avoid roll decided to avoid the attack.
    // 0x149
    bool mIsAvoid{};
    /// Whether an avoid roll has been performed before. The first call of changeToAvoid uses the
    /// passed-in flag instead of rolling.
    // 0x14a
    bool mHasRolledAvoid{};
    /// The state of the hold and shoot sequence that calc_ switches on. The constructor and enter_
    /// set it to 2 and calc_ changes it to 0 or 1 once the player aims a bow at the boss.
    // 0x14c
    s32 mState{2};
    // The members at 0x150, which enter_ initialises, have not been decompiled yet.
    // 0x150
    u8 _150[0x20];
    /// Interpolation factor of the rotation towards the target; it is passed to slerpTo.
    // 0x170
    f32 mRotateInterpRatio{};
    /// Whether the bone matrix is used for aiming instead of the actor matrix.
    // 0x174
    bool mIsBoneAimActive{};
    /// The handles of the bones the arrows are aimed from; enter_ sets them to "Arm_1_R" and
    /// "Arm_2_R".
    // 0x178
    ksys::act::BoneHandle mBoneHandleArm1R;
    // 0x220
    ksys::act::BoneHandle mBoneHandleArm2R;
    /// The access keys that are used to look up the two arm bones in the boss's model.
    // 0x2c8
    gsys::BoneAccessKeyEx mBoneAccessKey1;
    // 0x300
    gsys::BoneAccessKeyEx mBoneAccessKey2;
};
KSYS_CHECK_SIZE_NX150(SiteBossShootNormalArrowRoot, 0x338);

}  // namespace uking::ai
