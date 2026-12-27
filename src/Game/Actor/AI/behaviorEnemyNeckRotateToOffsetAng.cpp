#include "Game/Actor/AI/behaviorEnemyNeckRotateToOffsetAng.h"

namespace uking::behavior {

EnemyNeckRotateToOffsetAng::EnemyNeckRotateToOffsetAng(const InitArg& arg) : EnemyNeckRotate(arg) {}

EnemyNeckRotateToOffsetAng::~EnemyNeckRotateToOffsetAng() = default;

bool EnemyNeckRotateToOffsetAng::init_(sead::Heap* heap) {
    return EnemyNeckRotate::init_(heap);
}

void EnemyNeckRotateToOffsetAng::enter() {
    EnemyNeckRotate::enter();
}

void EnemyNeckRotateToOffsetAng::calc() {
    EnemyNeckRotate::calc();
}

void EnemyNeckRotateToOffsetAng::leave() {
    EnemyNeckRotate::leave();
}

void EnemyNeckRotateToOffsetAng::loadParams() {
    EnemyNeckRotate::loadParams();
    getF32(&mAngleXZ, "AngleXZ");
}

}  // namespace uking::behavior
