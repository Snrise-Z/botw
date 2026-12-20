#include "Game/Actor/AI/aiGiantNavMoveTarget.h"

#include <limits>
#include <math/seadMathCalcCommon.h>
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

GiantNavMoveTarget::GiantNavMoveTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GiantNavMoveTarget::~GiantNavMoveTarget() = default;

bool GiantNavMoveTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GiantNavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void GiantNavMoveTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GiantNavMoveTarget::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mTargetVMax_s, "TargetVMax");
    getStaticParam(&mTargetVMin_s, "TargetVMin");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GiantNavMoveTarget::FaceCentroidCallback::invoke(void* face) {
    const s32 type = ksys::phys::getNavMeshFaceType(face);
    if (type == 5 || type == 10)
        return false;

    auto* character = mCharacter;
    if (character->mFaceFilter) {
        if (!character->mFaceFilter->checkFace(character, type, false, nullptr))
            return false;
    } else {
        const f32 value = ksys::phys::getNavMeshFaceValueMaybe(character->mCharacterType, type);
        if (sead::Mathf::abs(value) > std::numeric_limits<f32>::max())
            return false;
    }

    if (mOutPos)
        ksys::phys::getNavMeshFaceCentroid(face, mOutPos);
    return true;
}

}  // namespace uking::ai
