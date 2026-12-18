#include "Game/Actor/Action/actionEat.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actLifeRecoveryInfo.h"

namespace uking::action {

Eat::Eat(const InitArg& arg) : StopBase(arg) {}

Eat::~Eat() = default;

void Eat::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    playEatAS();
}

void Eat::leave_() {
    if (auto* child = sead::DynamicCast<ksys::act::BaseProc>(mActor->getConnectedCalcChild()))
        child->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

    StopBase::leave_();
}

void Eat::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mIsHeal_s, "IsHeal");
}

void Eat::calc_() {
    StopBase::calc_();
    if (!isFinishedAS(0, 0))
        return;

    if (auto* child = sead::DynamicCast<ksys::act::BaseProc>(mActor->getConnectedCalcChild())) {
        child->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

        if (*mIsHeal_s) {
            if (mActor->getLifeRecoverInfo())
                mActor->getLifeRecoverInfo()->reset();

            auto* actor = mActor;
            const s32 max_life = actor->getMaxLife();
            if (auto* life = actor->getLife())
                *life = max_life;
        }

        setFinished();
    } else {
        setFailed();
    }
}

void Eat::playEatAS() {
    playAS("Eat", false, 0, 0, -1.0f);
}

}  // namespace uking::action
