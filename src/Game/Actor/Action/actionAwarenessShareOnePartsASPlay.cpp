#include "Game/Actor/Action/actionAwarenessShareOnePartsASPlay.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

AwarenessShareOnePartsASPlay::AwarenessShareOnePartsASPlay(const InitArg& arg)
    : OnetimeStopASPlay(arg), mMessageSender(*getActor()) {}

// NON_MATCHING: the compiler recomputes the address of the second payload link before resetting
// it instead of keeping it in a callee-saved register; the vtable stores and the link resets are
// identical. Codegen only.
AwarenessShareOnePartsASPlay::~AwarenessShareOnePartsASPlay() = default;

bool AwarenessShareOnePartsASPlay::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void AwarenessShareOnePartsASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
}

// Hands the actor's enemy target over to the parts actor named by "PartsKey" when the action ends,
// so that the parts actor continues the fight with the same target.
void AwarenessShareOnePartsASPlay::leave_() {
    OnetimeStopASPlay::leave_();

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString& parts_name = mPartsKey_s;
    ksys::act::BaseProcLink& parts_link =
        ksys::act::getActorPartsActor(enemy->getPartsActorList(), parts_name);
    if (!parts_link.hasProc())
        return;

    ksys::act::BaseProcLink* target_link = uking::ai::getEnemyTargetLink(mActor);
    ksys::act::Actor* actor = mActor;
    const sead::Vector3f* target_pos = uking::ai::getEnemyTargetPos(actor);

    mMessageSender.mLock.lock();
    if (target_link)
        mMessageSender.mTargetLink = *target_link;
    else
        mMessageSender.mTargetLink.reset();
    mMessageSender.mSenderLink.acquire(actor, false);
    mMessageSender.mNoticeType = 0;
    mMessageSender.mPriority = 2;
    mMessageSender.mPos = *target_pos;
    mMessageSender.mIsForce = false;
    mMessageSender.mLock.unlock();

    mMessageSender.sendMessageToProcLink(&parts_link, true);
}

void AwarenessShareOnePartsASPlay::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mPartsKey_s, "PartsKey");
}

void AwarenessShareOnePartsASPlay::calc_() {
    OnetimeStopASPlay::calc_();
}

}  // namespace uking::action
