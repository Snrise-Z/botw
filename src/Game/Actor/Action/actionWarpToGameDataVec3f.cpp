#include "Game/Actor/Action/actionWarpToGameDataVec3f.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Action/actionWarpTransform.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

WarpToGameDataVec3f::WarpToGameDataVec3f(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpToGameDataVec3f::~WarpToGameDataVec3f() = default;

bool WarpToGameDataVec3f::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WarpToGameDataVec3f::loadParams_() {
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mRotToVec3f_d, "RotToVec3f");
    getDynamicParam(&mGameDataVec3fWarpToPos_d, "GameDataVec3fWarpToPos");
    getDynamicParam(&mGameDataVec3fRotDir_d, "GameDataVec3fRotDir");
}

bool WarpToGameDataVec3f::oneShot_() {
    if (!mActor)
        return false;

    mScale.set(mActor->getScale());
    calcWarpMatrix();
    // A missing game data manager marks the action as failed but leaves the last matrix in use.
    mActor->setMtx(mWarpMtx, false, true);
    return true;
}

// NON_MATCHING: clang pairs scale stores differently and swaps the dot product's X and Y terms.
void WarpToGameDataVec3f::calcWarpMatrix() {
    sead::Vector3f target = sead::Vector3f::zero;
    sead::Vector3f rotation = sead::Vector3f::zero;
    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return;
    }
    mgr->getParam().get().getVec3f(&target, mGameDataVec3fWarpToPos_d);

    const sead::Vector3f offset(*mDestinationX_d, *mDestinationY_d, *mDestinationZ_d);
    rotation.y = sead::Mathf::deg2rad(*mDirectionY_d);
    sead::Matrix34f direction;
    direction.makeIdentity();
    if (*mRotToVec3f_d) {
        sead::Vector3f dir = sead::Vector3f::zero;
        if (mgr->getParam().get().getVec3f(&dir, mGameDataVec3fRotDir_d))
            applyWarpDirection(direction, dir);
    }
    makeWarpTransform(mWarpMtx, mScale, rotation, offset, direction, target);
}

}  // namespace uking::action
