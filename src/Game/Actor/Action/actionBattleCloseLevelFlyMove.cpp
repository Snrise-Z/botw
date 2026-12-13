#include "Game/Actor/Action/actionBattleCloseLevelFlyMove.h"

namespace uking::action {

BattleCloseLevelFlyMove::BattleCloseLevelFlyMove(const InitArg& arg)
    : BattleCloseLevelFlyMoveBase(arg) {}

// NON_MATCHING: the original's complete-object destructor also resets the vtable pointer before
// invoking the base destructor; this build emits a plain tail call to the base destructor and
// leaves the vtable alone (the base destructor resets it anyway). Destruction order and effects
// are identical.
BattleCloseLevelFlyMove::~BattleCloseLevelFlyMove() = default;

bool BattleCloseLevelFlyMove::init_(sead::Heap* heap) {
    return BattleCloseLevelFlyMoveBase::init_(heap);
}

void BattleCloseLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseLevelFlyMoveBase::enter_(params);
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void BattleCloseLevelFlyMove::leave_() {
    BattleCloseLevelFlyMoveBase::leave_();
}

void BattleCloseLevelFlyMove::loadParams_() {
    BattleCloseLevelFlyMoveBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void BattleCloseLevelFlyMove::calc_() {
    BattleCloseLevelFlyMoveBase::calc_();
}

}  // namespace uking::action
