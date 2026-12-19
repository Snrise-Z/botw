#include "Game/Actor/Action/actionAttack.h"

namespace uking::action {

Attack::Attack(const InitArg& arg) : StoppingAttackBase(arg), mAttackASController(this) {}

void Attack::enter_(ksys::act::ai::InlineParamPack* params) {
    StoppingAttackBase::enter_(params);

    playAttackAS();

    if (auto* controller = getAttackASController())
        controller->mAttackType = getAttackType();

    mFlags.reset(Flag::Changeable);
}

void Attack::leave_() {
    StoppingAttackBase::leave_();
}

void Attack::loadParams_() {
    StoppingAttackBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void Attack::calc_() {
    StoppingAttackBase::calc_();

    if (isAttackASFinished())
        setFinished();
}

void Attack::playAttackAS() {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

bool Attack::isAttackASFinished() {
    return isFinishedAS(0, 0);
}

u32 Attack::getAttackType() {
    return 1;
}

}  // namespace uking::action
