#include "Game/Actor/AI/aiReuseBulletPartsRoot.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message 0x03000007: received when the ball is no longer operated and should go back to sleep.
static constexpr u32 cSleepMessageType = 0x03000007;

ReuseBulletPartsRoot::ReuseBulletPartsRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ReuseBulletPartsRoot::~ReuseBulletPartsRoot() = default;

bool ReuseBulletPartsRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ReuseBulletPartsRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mShouldDisappear = false;
    if (mActor->getRootAi()->getI() == 2) {
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);
        if (auto* lod = mActor->getLodState())
            lod->getFlags10().set(0x40);
        changeChild("投擲生成");
    } else {
        changeChild("通常");
    }
}

bool ReuseBulletPartsRoot::checkGroundContact() {
    return true;
}

void ReuseBulletPartsRoot::calc_() {
    if (mShouldDisappear) {
        disappearAndSleepOrDelete();
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        disappearAndSleepOrDelete();
        if (isCurrentChild("投擲生成"))
            checkGroundContact();
    } else if (child->isChangeable()) {
        auto* life = mActor->getLife();
        if (life && *life <= 0)
            disappearAndSleepOrDelete();
    }
}

// NON_MATCHING: the compiler emits an out-of-line call to getDummyBaseProcLink() where the original
// inlines it and folds the hasProc() result into a conditional select; the logic is identical.
void ReuseBulletPartsRoot::disappearAndSleepOrDelete() {
    if (auto* die_info = mActor->getDieInfo())
        die_info->mState = 1;

    mActor->emitDisappearEffect();

    ksys::act::BaseProcLink* link = nullptr;
    if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(mActor)) {
        if (bullet->mLinkedActorLink.hasProc())
            link = &bullet->mLinkedActorLink;
    }

    if (!link) {
        auto& create_arg_link = mActor->getCreateArgBaseProcLink();
        link = create_arg_link.hasProc() ? &create_arg_link : &ksys::act::getDummyBaseProcLink();
    }

    if (link->hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (accessor.isDeletedOrDeleting())
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        else
            mActor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    } else {
        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

void ReuseBulletPartsRoot::leave_() {
    if (isActorDeletedOrDeleting())
        return;
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->reset();
}

// NON_MATCHING: the compiler lays out the `return false` block before the success block instead of
// after it; the instructions and the function size are otherwise identical.
bool ReuseBulletPartsRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cSleepMessageType) {
        disappearAndSleepOrDelete();
        return true;
    }

    if (!(mRepairParts.receive(message) & 1))
        return false;

    mShouldDisappear = true;
    return true;
}

void ReuseBulletPartsRoot::loadParams_() {}

}  // namespace uking::ai
