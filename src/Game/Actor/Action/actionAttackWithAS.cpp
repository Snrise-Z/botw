#include "Game/Actor/Action/actionAttackWithAS.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

AttackWithAS::AttackWithAS(const InitArg& arg) : TurnGiantAttack(arg) {}

bool AttackWithAS::init_(sead::Heap* heap) {
    return TurnGiantAttack::init_(heap);
}

void AttackWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnGiantAttack::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

AttackWithAS::~AttackWithAS() {
    asm("");
}

void AttackWithAS::leave_() {
    TurnGiantAttack::leave_();
}

void AttackWithAS::loadParams_() {
    TurnGiantAttack::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

// NON_MATCHING: the temporary safe string occupies a stack slot eight bytes higher in the
// original (its frame carries more padding). The values, the calls and the control flow are
// identical.
void AttackWithAS::calc_() {
    TurnGiantAttack::calc_();

    sead::SafeString as_name;
    if (uking::ai::checkASAttackEventStart(mActor, &as_name, 0, 0))
        onAttackEventStart(as_name);
    if (uking::ai::checkASAttackEventEnd(mActor, nullptr, 0, 0))
        onAttackEventEnd();

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
