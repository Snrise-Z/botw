#include "Game/Actor/AI/aiTargetLastAttackerPos.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

TargetLastAttackerPos::TargetLastAttackerPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetLastAttackerPos::~TargetLastAttackerPos() = default;

bool TargetLastAttackerPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetLastAttackerPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetLastAttackerPos::calc_() {
    TargetActorPos::calc_();
}

void TargetLastAttackerPos::leave_() {
    TargetActorPos::leave_();
}

void TargetLastAttackerPos::loadParams_() {
    TargetActorPos::loadParams_();
}

// NON_MATCHING: pure codegen difference. The original computes the cached transform's address by
// offsetting from the interest target link member, so the actor pointer is no longer live; our
// build keeps the actor pointer in an additional callee-saved register and loads the transform
// relative to it. The same fields are read and the same functions are called.
void TargetLastAttackerPos::getTargetPos(sead::Vector3f* pos) const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy) {
        pos->set(0.0f, 0.0f, 0.0f);
        return;
    }

    // Prefer the attacker's live transform; fall back to the transform the enemy cached when it
    // was last interested in that actor.
    if (!enemy->mInterestTargetLink.hasProc()) {
        enemy->mInterestTargetMtx.getTranslation(*pos);
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->mInterestTargetLink, &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

}  // namespace uking::ai
