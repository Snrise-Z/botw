#include "Game/Actor/AI/aiGolemRoot.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GolemRoot::GolemRoot(const InitArg& arg)
    : GolemRootBase(arg), mDropOreSender(&mActor->getMessageTransceiver()) {}

GolemRoot::~GolemRoot() {
    deleteWeakPointPartsActor();
}

// NON_MATCHING: the compiler swaps the registers holding the string vtable and "WeakPoint"
// and computes the parts list address earlier. Both temporaries and the call order are unchanged.
void GolemRoot::deleteWeakPointPartsActor() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;

    auto* parts = enemy->getPartsActorList();
    auto& link = ksys::act::getActorPartsActor(parts, "WeakPoint");
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    ksys::act::removeActorPartsActorRef(parts, "WeakPoint");
}

bool GolemRoot::init_(sead::Heap* heap) {
    return GolemRootBase::init_(heap);
}

void GolemRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    GolemRootBase::enter_(params);
}

void GolemRoot::leave_() {
    GolemRootBase::leave_();
    removeDamageCallbackTiming(mActor, &mDamageCallback);
}

bool GolemRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == 0x03000003 || message.getType().value == 0x03000004) {
        if (auto* parts = mActor->getPartsActorList()) {
            auto& link = ksys::act::getActorPartsActor(parts, "WeakPoint");
            if (link.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&link, &accessor);
                mActor->sendMessageOnProcessingThread(*accessor.getMessageTransceiverId(),
                                                      message.getType(), nullptr, true);
            }
        }
    }
    return EnemyRoot::handleMessage_(message);
}

void GolemRoot::loadParams_() {
    GolemRootBase::loadParams_();
    getStaticParam(&mClimbFinishTime_s, "ClimbFinishTime");
    getStaticParam(&mStandContactHeight_s, "StandContactHeight");
    getStaticParam(&mIsBreakContactTree_s, "IsBreakContactTree");
    getMapUnitParam(&mGolemWeakPointLocation_m, "GolemWeakPointLocation");
    getMapUnitParam(&mGolemSleepType_m, "GolemSleepType");
    getMapUnitParam(&mGolemWeakPointActor_m, "GolemWeakPointActor");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
}

}  // namespace uking::ai
