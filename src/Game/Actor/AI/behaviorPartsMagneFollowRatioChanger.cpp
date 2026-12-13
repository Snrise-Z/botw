#include "Game/Actor/AI/behaviorPartsMagneFollowRatioChanger.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::behavior {

PartsMagneFollowRatioChanger::PartsMagneFollowRatioChanger(const InitArg& arg)
    : Behavior(arg), mSender(*mActor) {}

bool PartsMagneFollowRatioChanger::init_(sead::Heap* heap) {
    return true;
}

void PartsMagneFollowRatioChanger::enter() {}

void PartsMagneFollowRatioChanger::calc() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString& partsName = mPartsName;
    auto& parts = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), partsName);
    if (!parts.hasProcInCalcState())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&parts, &accessor);
    if (accessor.isMagneGrabbed()) {
        mSender.mFollowRatio = *mRatio;
        mSender.sendMessageToProcLink(&parts, true);
    }
}

void PartsMagneFollowRatioChanger::leave() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString& partsName = mPartsName;
    auto& parts = ksys::act::getActorPartsActor(&enemy->getPartsActorList(), partsName);
    if (!parts.hasProcInCalcState())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&parts, &accessor);
    if (accessor.isMagneGrabbed()) {
        mSender.mFollowRatio = 1.0f;
        mSender.sendMessageToProcLink(&parts, true);
    }
}

void PartsMagneFollowRatioChanger::loadParams() {
    getF32(&mRatio, "Ratio");
    getString(&mPartsName, "PartsName");
}

}  // namespace uking::behavior
