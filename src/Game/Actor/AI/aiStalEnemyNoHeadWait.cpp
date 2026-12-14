#include "Game/Actor/AI/aiStalEnemyNoHeadWait.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiStalEnemyUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: ActorTimer's constructor initialises its timer to 1.0; the original zeroes it
// for this class. The timer is reset in enter_() before it is ever read.
StalEnemyNoHeadWait::StalEnemyNoHeadWait(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTimer(mActor) {}

StalEnemyNoHeadWait::~StalEnemyNoHeadWait() = default;

bool StalEnemyNoHeadWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StalEnemyNoHeadWait::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    mTimer.reset(*mRebootTimer_s);

    if (*mIsExistActiveActor_d) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("活動者有", &pack);
    } else if (*mIsExistLivingHead_d) {
        changeToSurvivorPresent();
    } else {
        changeChild("生存者無");
    }
}

void StalEnemyNoHeadWait::leave_() {
    ksys::act::ai::Ai::leave_();
}

void StalEnemyNoHeadWait::changeToSurvivorPresent() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addBool(false, "IsFinish", -1);
    mTimer.reset(*mRebootTimer_s);
    changeChild("生存者有", &pack);
}

void StalEnemyNoHeadWait::updateSurvivorPresentChild() {
    if (!isCurrentChild("生存者有"))
        return;

    const sead::Vector3f& pos = getActor()->getMtx().getTranslation();
    const f32 dx = pos.x - mTargetPos_d->x;
    const f32 dz = pos.z - mTargetPos_d->z;

    if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mRebootDistance_s) {
        if (!(mTimer.getValue() <= sead::Mathf::epsilon()))
            mTimer.update();

        if (mTimer.getValue() <= sead::Mathf::epsilon()) {
            if (auto* unit = uking::act::getStalEnemyUnitAITreeVar_0(getActor()))
                unit->mFlags |= static_cast<u8>(StalEnemyUnit::Flag::Reboot);
        }
    } else {
        mTimer.reset(*mRebootTimer_s);
    }
}

void StalEnemyNoHeadWait::calc_() {
    auto* child = getCurrentChild();

    if (isCurrentChild("活動者有")) {
        if (!*mIsExistLivingHead_d &&
            (child->isChangeable() || child->isFinished() || child->isFailed())) {
            changeChild("生存者無");
        } else if (!*mIsExistActiveActor_d &&
                   (child->isChangeable() || child->isFinished() || child->isFailed())) {
            changeToSurvivorPresent();
        } else if (child->isFinished() || child->isFailed()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("活動者有", &pack);
        } else {
            child->setDynamicParam(*mTargetPos_d, "TargetPos");
        }
    } else if (isCurrentChild("生存者有")) {
        child->setDynamicParam(*mIsExistActiveActor_d, "IsFinish");

        if (!*mIsExistLivingHead_d &&
            (child->isChangeable() || child->isFinished() || child->isFailed())) {
            changeChild("生存者無");
        } else if (*mIsExistActiveActor_d &&
                   (child->isChangeable() || child->isFinished() || child->isFailed())) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("活動者有", &pack);
        } else if (child->isFinished() || child->isFailed()) {
            changeToSurvivorPresent();
        } else {
            child->setDynamicParam(*mTargetPos_d, "TargetPos");
        }
    } else if (isCurrentChild("生存者無")) {
        if (*mIsExistActiveActor_d) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("活動者有", &pack);
        } else if (*mIsExistLivingHead_d) {
            changeToSurvivorPresent();
        } else if (child->isFinished() || child->isFailed()) {
            changeChild("生存者無");
        }
    }

    updateSurvivorPresentChild();
}

void StalEnemyNoHeadWait::loadParams_() {
    getStaticParam(&mRebootDistance_s, "RebootDistance");
    getStaticParam(&mRebootTimer_s, "RebootTimer");
    getDynamicParam(&mIsExistLivingHead_d, "IsExistLivingHead");
    getDynamicParam(&mIsExistActiveActor_d, "IsExistActiveActor");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
