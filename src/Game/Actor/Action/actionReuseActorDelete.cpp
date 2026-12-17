#include "Game/Actor/Action/actionReuseActorDelete.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actDieInfo.h"

namespace uking::action {

ReuseActorDelete::ReuseActorDelete(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ReuseActorDelete::~ReuseActorDelete() = default;

bool ReuseActorDelete::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: codegen only; the generated body is slightly larger than the original (380 vs 368
// bytes) because the actor pointer is reloaded from the member before each call instead of being
// kept in a register, and the shared sleep/delete tail is laid out differently. The same calls and
// stores are performed.
void ReuseActorDelete::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    // An actor that may not be reused is deleted as usual.
    if (!*mIsReuseActor_m) {
        if (auto* die_info = actor->getDieInfo())
            die_info->mState = 1;

        ai::callDeleteAndCreateDropAndEmit(actor, 0);
        return;
    }

    // The actor may still be reused if it is referenced by the actor that created it or, for
    // bullets, by the actor that owns it or the actor it is linked to.
    bool reuse_actor = false;
    if (*mIsCheckCreateParent_s && actor->getCreateArgBaseProcLink().hasProc()) {
        reuse_actor = true;
    } else if (auto* bullet = sead::DynamicCast<act::Bullet>(mActor)) {
        if (*mIsCheckBulletHolder_s && bullet->mLinkedActorLink.hasProc())
            reuse_actor = true;
        else if (*mIsCheckBulletAttacker_s && bullet->mOwnerLink.hasProc())
            reuse_actor = true;
    }

    if (!reuse_actor) {
        if (auto* die_info = mActor->getDieInfo())
            die_info->mState = 1;

        ai::callDeleteAndCreateDropAndEmit(mActor, 0);
        return;
    }

    // Make the actor disappear and put it to sleep so that it can be reused later.
    if (mActor->getState() == ksys::act::BaseProc::State::Delete || mActor->isDeleteRequested())
        return;

    if (auto* die_info = mActor->getDieInfo())
        die_info->mState = 1;

    mActor->emitDisappearEffect();
    mActor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

void ReuseActorDelete::leave_() {
    ksys::act::ai::Action::leave_();
}

void ReuseActorDelete::loadParams_() {
    getStaticParam(&mIsCheckCreateParent_s, "IsCheckCreateParent");
    getStaticParam(&mIsCheckBulletAttacker_s, "IsCheckBulletAttacker");
    getStaticParam(&mIsCheckBulletHolder_s, "IsCheckBulletHolder");
    getMapUnitParam(&mIsReuseActor_m, "IsReuseActor");
}

void ReuseActorDelete::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
