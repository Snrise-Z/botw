#include "Game/Actor/AI/behaviorPartsMagneFollowRatioChanger.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::behavior {

namespace {

/// The enemy's parts actor list lives at offset 0x1128. Enemy belongs to another task and does
/// not model that member yet, so the accessor is kept local to this file.
ksys::act::ActorParts& getPartsActorList(uking::act::Enemy& enemy) {
    return *reinterpret_cast<ksys::act::ActorParts*>(reinterpret_cast<u8*>(&enemy) + 0x1128);
}

}  // namespace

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
    auto* parts = ksys::act::getActorPartsActor(getPartsActorList(*enemy), partsName);
    if (!parts->hasProcInCalcState())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(parts, &accessor);
    if (accessor.isMagneGrabbed()) {
        mSender.mFollowRatio = *mRatio;
        mSender.sendMessageToProcLink(parts, true);
    }
}

void PartsMagneFollowRatioChanger::leave() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString& partsName = mPartsName;
    auto* parts = ksys::act::getActorPartsActor(getPartsActorList(*enemy), partsName);
    if (!parts->hasProcInCalcState())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(parts, &accessor);
    if (accessor.isMagneGrabbed()) {
        mSender.mFollowRatio = 1.0f;
        mSender.sendMessageToProcLink(parts, true);
    }
}

void PartsMagneFollowRatioChanger::loadParams() {
    getF32(&mRatio, "Ratio");
    getString(&mPartsName, "PartsName");
}

}  // namespace uking::behavior
