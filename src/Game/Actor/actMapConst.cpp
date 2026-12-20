#include "Game/Actor/actMapConst.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

MapConst::MapConst(const ksys::act::BaseProc::CreateArg& arg) : Actor(arg) {
    mJobPriority = 3;
}

// The DieInfo destructor is a no-op; calling it explicitly makes the compiler materialise the
// class vtable before the base destructor runs, as in the original.
MapConst::~MapConst() {
    mDieInfo.~DieInfo();
}

bool MapConst::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    return true;
}

void MapConst::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {}

void MapConst::enterCalcSetup() {
    mLife = getMaxHp();
    mIsActive = true;
    mTraverseDist = ksys::map::getActorTraverseDist(getName(), 1.0f);

    if (getFieldBodyGroup()) {
        getHomeMtx(&mMtx);
        onMtxUpdated();
    }

    if (getPhysics())
        getPhysics()->setSystemGroupHandlerForRigidBodySets();
}

void MapConst::onEnterCalcInit() {}

void MapConst::preCalc() {}

void MapConst::postCalc() {
    if (mActorFlags2.isOn(ActorFlag2::IsAnimDrivenTransform))
        return;

    if (getFieldBodyGroup()) {
        getHomeMtx(&mMtx);
        onMtxUpdated();

        auto* body = getMainBody();
        if (!body || body->isAddedToWorld())
            return;

        sead::Matrix34f mtx;
        body->getTransform(&mtx);
        if (!ksys::util::isMtx34Equal(mtx, mMtx, sead::Mathf::epsilon()))
            body->setTransform(mMtx, ksys::phys::PropagateToLinkedMotions{false});
    } else {
        auto* body = getMainBody();
        if (!body)
            return;

        sead::Matrix34f mtx;
        body->getTransform(&mtx);
        mMtx = mtx;
        onMtxUpdated();
    }
}

s32* MapConst::getLife() {
    return &mLife;
}

ksys::act::DieInfo* MapConst::getDieInfo() {
    return &mDieInfo;
}

}  // namespace uking::act
