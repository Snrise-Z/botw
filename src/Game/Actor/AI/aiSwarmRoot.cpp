#include "Game/Actor/AI/aiSwarmRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actSwarm.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

SwarmRoot::SwarmRoot(const InitArg& arg) : EnemyRoot(arg) {}

// NON_MATCHING: the compiler turns the destructor into a tail call to the base destructor and
// elides the (redundant) vtable store that the original performs before the tail call.
SwarmRoot::~SwarmRoot() {}

bool SwarmRoot::init_(sead::Heap* heap) {
    return EnemyRoot::init_(heap);
}

void SwarmRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::act::setSwarmASByNameChecked(mActor, mASName_s, true, false, 0, 0);
    EnemyRoot::enter_(params);
}

void SwarmRoot::calc_() {
    EnemyRoot::calc_();
}

void SwarmRoot::leave_() {
    EnemyRoot::leave_();
}

void SwarmRoot::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

bool SwarmRoot::shouldChangeToReaction() {
    // A swarm that has just taken stasis damage must not switch away from the damage reaction.
    auto* damage_mgr = mActor->getDamageMgr();
    if (damage_mgr && damage_mgr->getDamageType() == 6)
        return false;

    if (auto* swarm = sead::DynamicCast<uking::act::Swarm>(mActor)) {
        if (swarm->mIsStasised)
            return true;
    }

    return EnemyRoot::shouldChangeToReaction();
}

}  // namespace uking::ai
