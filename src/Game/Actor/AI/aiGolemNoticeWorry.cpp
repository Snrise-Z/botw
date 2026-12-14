#include "Game/Actor/AI/aiGolemNoticeWorry.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GolemNoticeWorry::GolemNoticeWorry(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GolemNoticeWorry::~GolemNoticeWorry() = default;

bool GolemNoticeWorry::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler schedules the forward-direction dot product
// and the loading of the turn start angle in a different order and assigns the operands to
// different registers; the computed value and the selected child are identical.
void GolemNoticeWorry::enter_(ksys::act::ai::InlineParamPack* params) {
    bool facing_target;
    {
        sead::Vector3f front_dir;
        uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);

        sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
        dir.y = 0.0f;
        dir.normalize();

        facing_target = front_dir.dot(dir) >= sead::Mathf::cos(*mTurnStartAngle_s);
    }

    if (facing_target) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("見まわす", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("回転", &pack);
    }
}

/// @return whether the actor is still tracking a source that matches the target actor.
bool GolemNoticeWorry::isTargetKnown() const {
    if (!mTargetActor_d->hasProc())
        return false;

    auto* awareness = mActor->getAwareness();
    if (!awareness || !awareness->mWorrySensor)
        return false;

    for (int i = 0, n = awareness->mWorrySensor->getSourcePool().getNumSources(); i < n; ++i) {
        auto* source = awareness->mWorrySensor->getSourcePool().getSource(i);
        if (source && source->getTargetLink() == *mTargetActor_d)
            return true;
    }
    return false;
}

// NON_MATCHING: pure codegen difference. The awareness source scan is emitted with a different loop
// counter form and the pool size is loaded in a different order; the sources visited and the result
// are identical.
void GolemNoticeWorry::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回転")) {
            changeChild("待機");
        } else if (isCurrentChild("待機")) {
            if (isTargetKnown()) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("見まわす", &pack);
            } else {
                setFinished();
            }
        } else {
            changeChild("待機");
        }
    } else if (child->isChangeable() && !isCurrentChild("待機") && !isTargetKnown()) {
        changeChild("待機");
    }
}

void GolemNoticeWorry::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GolemNoticeWorry::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
