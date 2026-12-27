#include "Game/Actor/AI/aiCapturedActorRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

// NON_MATCHING: the compiler reuses the hit filter address as the base for the remaining stores.
// Both initialize the entry's callback and clear the timers without touching the flee target.
CapturedActorRoot::CapturedActorRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CapturedActorRoot::~CapturedActorRoot() = default;

bool CapturedActorRoot::init_(sead::Heap*) {
    applyParams();
    return true;
}

void CapturedActorRoot::applyParams() {
    const auto* root = mActor->getRootAi();
    mIsLocatorSpawn = (root && root->getI() == 4) || *mIsLocatorCreate_m;
    if (mActor->hasPlacementLinkWithTypeFreeze())
        mIsFrozen = true;

    bool* is_amiibo = nullptr;
    if (mActor->getRootAi()->getAITreeVariable(&is_amiibo, "IsAmiibo"))
        mIsAmiibo = *is_amiibo;
}

bool CapturedActorRoot::shouldDeleteAfterFlee() {
    return true;
}

void CapturedActorRoot::changeToDeath() {
    if (isCurrentChild("死亡"))
        return;

    if (*mIsDeleteWhenDead_s)
        ksys::act::disableAllAttClients(mActor);
    else
        ksys::act::enableAttClient(mActor, "NoticeDo");
    changeChild("死亡");
}

void CapturedActorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void CapturedActorRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CapturedActorRoot::loadParams_() {
    getStaticParam(&mInvalidTgtTimerVal_s, "InvalidTgtTimerVal");
    getStaticParam(&mInvalidEscapeTimerVal_s, "InvalidEscapeTimerVal");
    getStaticParam(&mIsDeleteWhenDead_s, "IsDeleteWhenDead");
    getStaticParam(&mIsDeadWhenPut_s, "IsDeadWhenPut");
    getStaticParam(&mIsEscapeWhenPut_s, "IsEscapeWhenPut");
    getStaticParam(&mIsDeadWhenDrop_s, "IsDeadWhenDrop");
    getMapUnitParam(&mIsPlayerPut_m, "IsPlayerPut");
    getMapUnitParam(&mIsLocatorCreate_m, "IsLocatorCreate");
    getMapUnitParam(&mIsCreateDead_m, "IsCreateDead");
    mActor->getRootAi()->getAITreeVariable2(&mIsDrop_a, "IsDrop");
}

}  // namespace uking::ai
