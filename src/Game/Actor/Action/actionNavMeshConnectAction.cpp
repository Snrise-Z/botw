#include "Game/Actor/Action/actionNavMeshConnectAction.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

NavMeshConnectAction::NavMeshConnectAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NavMeshConnectAction::~NavMeshConnectAction() = default;

bool NavMeshConnectAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: only instruction scheduling differs; the original keeps the translation components
// live across the sin/cos calls and adds the vertical offset last, while this build adds it first.
void NavMeshConnectAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = sead::Mathf::infinity();
    mIsReady = 0;
    mIsBodyInWorld = 0;

    auto* body = getActor()->getPhysics()->findBodyGroupByName("NavMeshConnect");
    if (!body)
        return;

    auto* map_object = getActor()->getMapObject();
    auto* link_data = map_object ? map_object->getLinkData() : nullptr;
    if (!link_data || link_data->mObjects.size() != 1) {
        body->removeFromWorld();
        return;
    }

    auto* obj = link_data->mObjects[0];
    mMatrix.makeRT(obj->getRotate(), obj->getTranslate() + sead::Vector3f(0.0f, 1.5f, 0.0f));
    mIsReady = 1;
}

void NavMeshConnectAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void NavMeshConnectAction::loadParams_() {}

// NON_MATCHING: the compiler sinks the mIsBodyInWorld store into the shared tail, selecting the
// value in a register, instead of storing it inside each branch; codegen only.
void NavMeshConnectAction::calc_() {
    if (!mIsReady)
        return;

    ksys::Timer::update(&mTimer, 1.0f);
    if (mTimer < 30.0f)
        return;

    auto* body = getActor()->getPhysics()->findBodyGroupByName("NavMeshConnect");
    if (!body)
        return;

    if (getActor()->checkBasicSig()) {
        if (!mIsBodyInWorld)
            return;
        body->removeFromWorld();
        mIsBodyInWorld = 0;
    } else {
        if (mIsBodyInWorld)
            return;
        body->setTransform(mMatrix);
        body->addToWorld();
        mIsBodyInWorld = 1;
    }
    mTimer = 0.0f;
}

}  // namespace uking::action
