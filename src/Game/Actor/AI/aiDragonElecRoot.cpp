#include "Game/Actor/AI/aiDragonElecRoot.h"

#include "Game/Actor/actActorInstParams.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"

namespace uking::ai {

DragonElecRoot::DragonElecRoot(const InitArg& arg) : DragonRoot(arg) {}

DragonElecRoot::~DragonElecRoot() = default;

bool DragonElecRoot::init_(sead::Heap* heap) {
    return DragonRoot::init_(heap);
}

void DragonElecRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    DragonRoot::enter_(params);
}

void DragonElecRoot::leave_() {
    DragonRoot::leave_();
}

void DragonElecRoot::loadParams_() {
    DragonRoot::loadParams_();
}

void DragonElecRoot::calc_() {
    DragonRoot::calc_();

    if (isCurrentChild("停止"))
        changeChild("帰還");
}

// NON_MATCHING: pure codegen differences. The original compiler inlined the trivial
// BaseProcHeapMgr::getHeap() accessor and read the heap member directly, while this build emits a
// call to the out-of-line getter; the instruction order around the instance parameter pack is
// also scheduled differently. Every call and stored value is identical.
void DragonElecRoot::createElementBall(const sead::Vector3f& pos) {
    uking::act::ActorInstParams params;
    params->addPosition(pos);

    ksys::act::ActorCreator::instance()->requestCreateActor(
        "DragonThunderBall", ksys::act::BaseProcHeapMgr::instance()->getHeap(), nullptr, &params,
        nullptr, 2);
}

void DragonElecRoot::updateNearPlayerEffects() {
    DragonRoot::updateNearPlayerEffects();
}

}  // namespace uking::ai
