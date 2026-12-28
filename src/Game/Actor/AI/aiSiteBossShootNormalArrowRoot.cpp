#include "Game/Actor/AI/aiSiteBossShootNormalArrowRoot.h"

#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

SiteBossShootNormalArrowRoot::SiteBossShootNormalArrowRoot(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

SiteBossShootNormalArrowRoot::~SiteBossShootNormalArrowRoot() = default;

bool SiteBossShootNormalArrowRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossShootNormalArrowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SiteBossShootNormalArrowRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SiteBossShootNormalArrowRoot::loadParams_() {
    getStaticParam(&mArrowNum_s, "ArrowNum");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mAvoidCountMax_s, "AvoidCountMax");
    getStaticParam(&mSeqAvoidRate_s, "SeqAvoidRate");
    getStaticParam(&mUpDownAvoidRate_s, "UpDownAvoidRate");
    getStaticParam(&mHoldTime_s, "HoldTime");
    getStaticParam(&mInitHoldTime_s, "InitHoldTime");
    getStaticParam(&mAvoidLifeRate_s, "AvoidLifeRate");
    getStaticParam(&mAvoidAngle_s, "AvoidAngle");
    getStaticParam(&mAvoidDist_s, "AvoidDist");
    getStaticParam(&mAvoidDistRand_s, "AvoidDistRand");
    getStaticParam(&mAvoidWaitCount_s, "AvoidWaitCount");
    getStaticParam(&mAvoidWaitCountRand_s, "AvoidWaitCountRand");
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mTrigEventAtHold_s, "TrigEventAtHold");
    getStaticParam(&mSpineControlOffsetAngleLR_s, "SpineControlOffsetAngleLR");
    getStaticParam(&mSpineControlOffsetAngleUD_s, "SpineControlOffsetAngleUD");
    getStaticParam(&mIsFinishAtNoDevice_s, "IsFinishAtNoDevice");
    getStaticParam(&mIsIgnoreCancelAttack_s, "IsIgnoreCancelAttack");
    getStaticParam(&mIsKeepDistance_s, "IsKeepDistance");
    getStaticParam(&mArrowName_s, "ArrowName");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: Only the operands of the final Y and Z additions are exchanged. The XZ test
// rejects NaNs, and both Y operands come from the same position component.
void SiteBossShootNormalArrowRoot::pushOutToKeepDistanceXZ() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f target;
    getShootTargetPos(&target);

    sead::Vector3f dir{pos.x - target.x, 0.0f, pos.z - target.z};
    if (dir.x * dir.x + dir.z * dir.z <= sead::Mathf::square(*mKeepDistance_s)) {
        dir.normalize();
        auto dest = dir * *mKeepDistance_s + target;
        dest.y = pos.y;
        pos += (dest - pos) * 0.2f;
        if (auto* cc = mActor->getCharacterController())
            cc->setPosition(pos);
    }
}

void SiteBossShootNormalArrowRoot::registerCreatedArrow(ksys::act::Actor* actor, s32 index) {
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor))
        boss->mChildActors.setNormalArrow(actor, index);
}

void SiteBossShootNormalArrowRoot::changeToChildDeviceShoot() {
    changeChild("子機発射");
}

void SiteBossShootNormalArrowRoot::onStartHold() {}

void SiteBossShootNormalArrowRoot::onHoldTimerEnd() {}

void SiteBossShootNormalArrowRoot::onAllArrowsShotMaybe() {}

bool SiteBossShootNormalArrowRoot::canContinueShooting() {
    return true;
}

bool SiteBossShootNormalArrowRoot::isChangeable() const {
    return false;
}

}  // namespace uking::ai
