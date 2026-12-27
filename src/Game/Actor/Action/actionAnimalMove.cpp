#include "Game/Actor/Action/actionAnimalMove.h"

#include "Game/Actor/actWeapon.h"

namespace uking::action {

AnimalMove::AnimalMove(const InitArg& arg) : AnimalMoveBase(arg) {}

AnimalMove::~AnimalMove() = default;

bool AnimalMove::init_(sead::Heap* heap) {
    return AnimalMoveBase::init_(heap);
}

void AnimalMove::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalMoveBase::enter_(params);
}

void AnimalMove::leave_() {
    AnimalMoveBase::leave_();
}

void AnimalMove::loadParams_() {
    AnimalMoveBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mFinRadius_s, "FinRadius");
}

void AnimalMove::calc_() {
    AnimalMoveBase::calc_();
}

bool AnimalMove::isGoalReached(f32 distance) {
    const f32 radius = *mFinRadius_s;
    return radius + act::getWeaponAttackRange(mActor, *mWeaponIdx_s) >= distance;
}

}  // namespace uking::action
