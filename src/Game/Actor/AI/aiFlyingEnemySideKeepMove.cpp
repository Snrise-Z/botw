#include "Game/Actor/AI/aiFlyingEnemySideKeepMove.h"

#include <utility>

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

FlyingEnemySideKeepMove::FlyingEnemySideKeepMove(const InitArg& arg)
    : FlyingEnemyDistanceKeepMove(arg) {}

FlyingEnemySideKeepMove::~FlyingEnemySideKeepMove() = default;

bool FlyingEnemySideKeepMove::init_(sead::Heap* heap) {
    return FlyingEnemyDistanceKeepMove::init_(heap);
}

// NON_MATCHING: The switch is lowered to comparisons instead of a four-entry jump table.
void FlyingEnemySideKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (*mSideDirType_s) {
    case 1:
        calcSideKeepDirPositive(&mKeepDir);
        break;
    case 2:
        calcSideKeepDirNegative(&mKeepDir);
        break;
    case 4:
        calcSideKeepDirNegative(&mKeepDir);
        updateSideDirection();
        break;
    case 3:
    default:
        calcSideKeepDirPositive(&mKeepDir);
        updateSideDirection();
        break;
    }
    mSideCheckTimer = ActorFrameCounter(mActor);
    mSideCheckTimer.reset(15.0f);
    FlyingEnemyDistanceKeepMove::enter_(params);
}

// NON_MATCHING: The two candidate position addresses are prepared in the opposite order
// when retaining the current side. The order of the ray casts is unchanged.
void FlyingEnemySideKeepMove::updateSideDirection() {
    if (*mSideDirType_s == 1 || *mSideDirType_s == 2)
        return;

    auto dir = mKeepDir;
    if (*mSideDirType_s == 3)
        calcSideKeepDirPositive(&dir);
    else if (*mSideDirType_s == 4)
        calcSideKeepDirNegative(&dir);

    sead::Vector3f keep_pos, opposite_pos;
    calcPosInTargetSpace(&keep_pos, dir);
    calcPosInTargetSpace(&opposite_pos, -dir);
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    const auto* first = &keep_pos;
    const auto* second = &opposite_pos;
    if (*mSideDirType_s == 0 &&
        (pos - keep_pos).squaredLength() > (pos - opposite_pos).squaredLength()) {
        dir.negate();
        std::swap(first, second);
    }

    // Change sides only if the preferred path is blocked and the alternative is clear.
    if (act::rayCastSimple(pos, *first, nullptr, nullptr, nullptr, 0.0f) &&
        !act::rayCastSimple(pos, *second, nullptr, nullptr, nullptr, 0.0f))
        dir.negate();
    mKeepDir = dir;
}

void FlyingEnemySideKeepMove::leave_() {
    FlyingEnemyDistanceKeepMove::leave_();
}

void FlyingEnemySideKeepMove::loadParams_() {
    FlyingEnemyDistanceKeepMove::loadParams_();
    getStaticParam(&mSideDirType_s, "SideDirType");
}

void FlyingEnemySideKeepMove::getKeepDir(sead::Vector3f* dir) {
    *dir = mKeepDir;
}

void FlyingEnemySideKeepMove::calcSideKeepDirPositive(sead::Vector3f* dir) {
    *dir = sead::Vector3f::ex;
}

void FlyingEnemySideKeepMove::calcSideKeepDirNegative(sead::Vector3f* dir) {
    *dir = -sead::Vector3f::ex;
}

}  // namespace uking::ai
