#include "Game/Actor/AI/aiEnemyNoticeSoundWithUI.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNoticeSoundWithUI::EnemyNoticeSoundWithUI(const InitArg& arg) : EnemyNoticeSound(arg) {}

// NON_MATCHING: pure codegen difference. The compiler emits a tail call to the base class's empty
// destructor instead of inlining it and tail-calling the Ai destructor directly.
EnemyNoticeSoundWithUI::~EnemyNoticeSoundWithUI() = default;

bool EnemyNoticeSoundWithUI::init_(sead::Heap* heap) {
    return EnemyNoticeSound::init_(heap);
}

void EnemyNoticeSoundWithUI::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeSound::enter_(params);

    mTargetActorLink = *mTargetActor_d;

    // The notice UI is only shown for targets that are not prey, and that are either the player
    // or something that is not a living creature.
    if (!isPreyOrSwarm(mTargetActor_d) &&
        (isPlayerProfile(mTargetActor_d) || isNotLivingCreature(mTargetActor_d))) {
        getActor()->requestNoticeUIState(2, 0.0f);
    }
}

void EnemyNoticeSoundWithUI::calc_() {
    EnemyNoticeSound::calc_();

    if (!isCurrentChild("行動"))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    if (mTargetActorLink == *mTargetActor_d)
        return;

    auto* links = getEnemyOrNpcNoticedActorLinks(getActor());
    if (getCurrentChild()->isChangeable() &&
        (!links || !uking::act::hasProcLinkWithFlags(links, mTargetActor_d, 4, 1))) {
        changeToNoticeChildMaybe();
    }

    mTargetActorLink = *mTargetActor_d;
}

void EnemyNoticeSoundWithUI::leave_() {
    EnemyNoticeSound::leave_();
    getActor()->requestNoticeUIState(0, 0.0f);
}

void EnemyNoticeSoundWithUI::loadParams_() {
    EnemyNoticeSound::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
