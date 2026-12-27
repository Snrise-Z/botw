#include "Game/Actor/AI/behaviorEnemyFrontNeckRotate.h"

namespace uking::behavior {

EnemyFrontNeckRotate::EnemyFrontNeckRotate(const InitArg& arg) : EnemyNeckRotate(arg) {}

EnemyFrontNeckRotate::~EnemyFrontNeckRotate() = default;

bool EnemyFrontNeckRotate::init_(sead::Heap* heap) {
    return EnemyNeckRotate::init_(heap);
}

void EnemyFrontNeckRotate::enter() {
    EnemyNeckRotate::enter();
}

void EnemyFrontNeckRotate::leave() {
    EnemyNeckRotate::leave();
}

void EnemyFrontNeckRotate::loadParams() {
    EnemyNeckRotate::loadParams();
    getF32(&mFrontAngleXZ, "FrontAngleXZ");
}

}  // namespace uking::behavior
