#include "Game/Actor/Action/actionFreezedInIce.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

FreezedInIce::FreezedInIce(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool FreezedInIce::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FreezedInIce::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->removeFromWorld(false);

    if (mActor->getASList()->hasAS("FreezedInIce"))
        playAS("FreezedInIce", false, 0, 0, -1.0f);

    if (auto* physics = mActor->getPhysics())
        physics->enableModelEffect();

    if (auto* xlink = mActor->getXLink())
        xlink->mFlags |= static_cast<u32>(ksys::xlink::ActorEffects::Flag::Frozen);

    if (auto* holder = mActor->getAwarenessSourceHolder())
        holder->mIsFrozen = true;
}

void FreezedInIce::leave_() {
    auto* actor = mActor;

    if (auto* physics = actor->getPhysics()) {
        physics->disableModelEffect();
        physics->addToWorld();
    }

    if (auto* nav = actor->getNavMeshCharacter())
        ksys::phys::HavokAI::instance()->unregisterCharacter(nav);

    actor->addTgtFarBodiesToWorld();

    if (auto* xlink = mActor->getXLink())
        xlink->mFlags &= ~static_cast<u32>(ksys::xlink::ActorEffects::Flag::Frozen);

    if (auto* holder = mActor->getAwarenessSourceHolder())
        holder->mIsFrozen = false;
}

void FreezedInIce::loadParams_() {}

void FreezedInIce::calc_() {
    if (!mActor->checkFreezeSignal())
        setFinished();
}

}  // namespace uking::action
