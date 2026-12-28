#include "Game/Actor/Action/actionSiteBossSpearAttackBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"

namespace uking::action {

SiteBossSpearAttackBase::SiteBossSpearAttackBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SiteBossSpearAttackBase::~SiteBossSpearAttackBase() = default;

bool SiteBossSpearAttackBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossSpearAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

// NON_MATCHING: The pending weapon fields are written in a different order before being copied.
// The compiler also computes separate addresses for the flag bytes when restoring the spear state.
void SiteBossSpearAttackBase::leave_() {
    ksys::act::WeaponBase::PendingData data;
    data.action = 1;
    data.action_arg = 0;
    data.value = 1.0f;
    data.rate = 1.0f;
    data.dir_type = -1;
    data.flag = false;
    data.attack_flag0 = 1;
    data.attack_flag1 = 1;
    data.attack_flag2 = 0;
    data.attack_flag3 = 1;
    data.attack_flag4 = false;
    ai::setEquippedWeaponPendingData(mActor, 0, &data);

    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor)) {
        auto& state = boss->mSpearState;
        if (state.mAreFlagsSaved) {
            state.mFlags = state.mSavedFlags;
            state.mAreFlagsSaved = false;
        }
        if (state.mAreValuesSaved) {
            state.mTargetOffsetLowAtRotate = state.mSavedTargetOffsetLowAtRotate;
            state.mTargetOffsetHighAtRotate = state.mSavedTargetOffsetHighAtRotate;
            state.mAreValuesSaved = false;
        }
    }
}

void SiteBossSpearAttackBase::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mTargetOffsetLowAtRotate_s, "TargetOffsetLowAtRotate");
    getStaticParam(&mTargetOffsetHighAtRotate_s, "TargetOffsetHighAtRotate");
    getStaticParam(&mCanBreakIceBlock_s, "CanBreakIceBlock");
    getStaticParam(&mIsOnSpine1Rotate_s, "IsOnSpine1Rotate");
    getStaticParam(&mIsOnSpine2Rotate_s, "IsOnSpine2Rotate");
    getStaticParam(&mIsOnSpine3Rotate_s, "IsOnSpine3Rotate");
    getStaticParam(&mCanJustAvoid_s, "CanJustAvoid");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void SiteBossSpearAttackBase::calc_() {
    ksys::act::ai::Action::calc_();
}

s32 SiteBossSpearAttackBase::getAttackAttr() {
    return 0x142;
}

s32 SiteBossSpearAttackBase::getAttackPower() {
    u32 count = act::getNumberOfDeadBlights();
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor)) {
        const u32 scale = boss->mStrengthScaleType & ~3u;
        if (scale == 4)
            count = 3;
        else if (scale == 8)
            count = 4;
    }
    return s32(u32(*mAttackPower_s) + u32(*mAddAttackPower_s) * count);
}

bool SiteBossSpearAttackBase::isFinished() const {
    return isFinishedAS(0, 0);
}

s32 SiteBossSpearAttackBase::getAtMinDamage() {
    return *mAtMinDamage_s;
}

}  // namespace uking::action
