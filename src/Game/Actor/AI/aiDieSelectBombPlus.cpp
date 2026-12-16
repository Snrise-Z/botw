#include "Game/Actor/AI/aiDieSelectBombPlus.h"

namespace uking::ai {

DieSelectBombPlus::DieSelectBombPlus(const InitArg& arg) : DieSelect(arg) {}

DieSelectBombPlus::~DieSelectBombPlus() = default;

bool DieSelectBombPlus::init_(sead::Heap* heap) {
    return DieSelect::init_(heap);
}

void DieSelectBombPlus::enter_(ksys::act::ai::InlineParamPack* params) {
    DieSelect::enter_(params);
}

void DieSelectBombPlus::leave_() {
    DieSelect::leave_();
}

void DieSelectBombPlus::loadParams_() {
    DieSelect::loadParams_();
}

void DieSelectBombPlus::changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                                         bool silent_kill) {
    if (reaction_type == 4) {
        changeChild("爆死");
        return;
    }

    DieSelect::changeToDieState(reaction_type, damage_type, sp_hit, silent_kill);
}

void DieSelectBombPlus::calc_() {
    DieSelect::calc_();
}

}  // namespace uking::ai
