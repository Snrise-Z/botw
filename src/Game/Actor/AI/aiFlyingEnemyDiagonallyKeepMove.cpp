#include "Game/Actor/AI/aiFlyingEnemyDiagonallyKeepMove.h"

#include <math/seadMatrix.h>

namespace uking::ai {

FlyingEnemyDiagonallyKeepMove::FlyingEnemyDiagonallyKeepMove(const InitArg& arg)
    : FlyingEnemySideKeepMove(arg) {}

FlyingEnemyDiagonallyKeepMove::~FlyingEnemyDiagonallyKeepMove() = default;

void FlyingEnemyDiagonallyKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingEnemySideKeepMove::enter_(params);
}

void FlyingEnemyDiagonallyKeepMove::leave_() {
    FlyingEnemySideKeepMove::leave_();
}

void FlyingEnemyDiagonallyKeepMove::loadParams_() {
    FlyingEnemySideKeepMove::loadParams_();
    getStaticParam(&mDiagAngle_s, "DiagAngle");
}

// NON_MATCHING: The independent products for the rotation matrix are scheduled differently.
void FlyingEnemyDiagonallyKeepMove::calcSideKeepDirPositive(sead::Vector3f* dir) {
    *dir = sead::Vector3f::ex;
    sead::Matrix33f rotation;
    rotation.makeR(sead::Vector3f::ey * -*mDiagAngle_s);
    dir->rotate(rotation);
}

// NON_MATCHING: The independent products for the rotation matrix are scheduled differently.
void FlyingEnemyDiagonallyKeepMove::calcSideKeepDirNegative(sead::Vector3f* dir) {
    *dir = -sead::Vector3f::ex;
    sead::Matrix33f rotation;
    rotation.makeR(sead::Vector3f::ey * *mDiagAngle_s);
    dir->rotate(rotation);
}

}  // namespace uking::ai
