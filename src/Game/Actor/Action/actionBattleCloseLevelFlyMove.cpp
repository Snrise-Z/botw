#include "Game/Actor/Action/actionBattleCloseLevelFlyMove.h"

namespace uking::action {

BattleCloseLevelFlyMove::BattleCloseLevelFlyMove(const InitArg& arg)
    : BattleCloseLevelFlyMoveBase(arg) {}

// The empty asm barrier stops clang from folding this destructor into the base destructor and
// dropping the vtable reset the original performs.
BattleCloseLevelFlyMove::~BattleCloseLevelFlyMove() {
    asm("");
}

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
