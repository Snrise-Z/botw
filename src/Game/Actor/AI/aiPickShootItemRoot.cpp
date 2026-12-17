#include "Game/Actor/AI/aiPickShootItemRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::ai {

PickShootItemRoot::PickShootItemRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PickShootItemRoot::~PickShootItemRoot() = default;

void PickShootItemRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    ksys::act::removeActorPhysicsFromWorld(mActor);
    changeChild("待機");
}

// NON_MATCHING: pure codegen difference (clang materialises the addresses of the child action
// names at slightly different points relative to the actor flag stores and the timer stores);
// the instructions, their operands and their values are otherwise identical.
void PickShootItemRoot::calc_() {
    if (isCurrentChild("待機")) {
        if (!mActor->getConnectedCalcParent()) {
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
            return;
        }

        if (!uking::ai::isCarried(mActor))
            return;

        ksys::act::addActorPhysicsToWorld(mActor);
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        changeChild("所持");
    } else if (isCurrentChild("所持")) {
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return;

        ksys::act::addActorPhysicsToWorld(mActor);
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        mTimer.reset(static_cast<f32>(*mRemainTime_s));
        changeChild("落下");
    } else {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon())
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

void PickShootItemRoot::loadParams_() {
    getStaticParam(&mRemainTime_s, "RemainTime");
}

}  // namespace uking::ai
