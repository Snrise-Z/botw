#include "Game/Actor/Action/actionHorseSwimToTargetActor.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

HorseSwimToTargetActor::HorseSwimToTargetActor(const InitArg& arg) : HorseSwim(arg) {}

HorseSwimToTargetActor::~HorseSwimToTargetActor() = default;

bool HorseSwimToTargetActor::init_(sead::Heap* heap) {
    return HorseSwim::init_(heap);
}

void HorseSwimToTargetActor::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseSwim::enter_(params);
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh) {
        setFailed();
        return;
    }

    ksys::act::ActorLinkConstDataAccess target;
    if (!ksys::act::acquireActor(mTargetActor_d, &target)) {
        setFailed();
        return;
    }

    sead::Vector3f pos;
    target.getActorMtx().getTranslation(pos);
    nav_mesh->setGoalPos(pos);
}

void HorseSwimToTargetActor::leave_() {
    HorseSwim::leave_();
}

void HorseSwimToTargetActor::loadParams_() {
    HorseSwim::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void HorseSwimToTargetActor::calc_() {
    HorseSwim::calc_();
}

}  // namespace uking::action
