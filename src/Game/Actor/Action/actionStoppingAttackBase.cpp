#include "Game/Actor/Action/actionStoppingAttackBase.h"

#include "Game/Actor/Action/actionAttackASController.h"

namespace uking::action {

StoppingAttackBase::StoppingAttackBase(const InitArg& arg) : StopBase(arg) {}

StoppingAttackBase::~StoppingAttackBase() = default;

bool StoppingAttackBase::init_(sead::Heap* heap) {
    return getAttackASController()->init(heap);
}

void StoppingAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    AttackASController* controller = getAttackASController();
    controller->resetFlags();
    controller->enter(params);
    StopBase::enter_(params);
}

void StoppingAttackBase::leave_() {
    StopBase::leave_();
    getAttackASController()->leave();
}

void StoppingAttackBase::loadParams_() {
    StopBase::loadParams_();
    getAttackASController()->loadParams();
}

void StoppingAttackBase::calc_() {
    StopBase::calc_();
    getAttackASController()->calc();
}

}  // namespace uking::action
