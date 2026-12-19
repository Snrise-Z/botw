#include "Game/Actor/AI/aiCreationNestOnTree.h"

#include "Game/Actor/System/actCreationNestSwarmCtrl.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

CreationNestOnTree::CreationNestOnTree(const InitArg& arg) : ItemOnTree(arg) {
    uking::act::initCreationNestSwarmCtrl(&mSwarmCtrl, getActor());
}

// NON_MATCHING: our compiler emits a call to the out-of-line ItemOnTree destructor before the
// base destructor instead of folding the trivial base destructor into the ItemRoot call.
CreationNestOnTree::~CreationNestOnTree() {
    uking::act::destroyCreationNestSwarmCtrl(&mSwarmCtrl);
}

bool CreationNestOnTree::init_(sead::Heap* heap) {
    if (!ItemOnTree::init_(heap))
        return false;

    const bool has_map_object = getActor()->getMapObject() != nullptr;
    return uking::act::createNestSwarmActor(&mSwarmCtrl, heap, uking::act::cNestSwarmActorName,
                                            has_map_object);
}

void CreationNestOnTree::enter_(ksys::act::ai::InlineParamPack* params) {
    ItemOnTree::enter_(params);
    auto* actor = getActor();
    uking::act::resetNestSwarmOnEnter(&mSwarmCtrl);
    mSwarmCtrl.mTargetEscapedRadius = *mTargetEscapedRadius_s;

    if (auto* awareness = actor->getAwareness())
        awareness->enable();
}

void CreationNestOnTree::calc_() {
    ItemOnTree::calc_();
    uking::act::calcNestSwarm(&mSwarmCtrl);
}

void CreationNestOnTree::leave_() {
    uking::act::leaveNestSwarmCtrl(&mSwarmCtrl);
    ItemOnTree::leave_();
}

void CreationNestOnTree::changeToBreakOff() {
    uking::act::findNearestBeeTargetAndAttack(&mSwarmCtrl);
    uking::act::sendNestSwarmReturnMessageMaybe(&mSwarmCtrl, false);
    mSwarmCtrl.mIsBreakOff = true;

    if (auto* awareness = getActor()->getAwareness())
        awareness->disable();

    ItemOnTree::changeToBreakOff();
}

void CreationNestOnTree::loadParams_() {
    ItemOnTree::loadParams_();
    getStaticParam(&mActorNum_s, "ActorNum");
    getStaticParam(&mTargetEscapedRadius_s, "TargetEscapedRadius");
    getStaticParam(&mIsRemainNum_s, "IsRemainNum");
}

}  // namespace uking::ai
