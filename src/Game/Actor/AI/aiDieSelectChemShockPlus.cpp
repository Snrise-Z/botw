#include "Game/Actor/AI/aiDieSelectChemShockPlus.h"

namespace uking::ai {

DieSelectChemShockPlus::DieSelectChemShockPlus(const InitArg& arg) : DieSelectChemicalPlus(arg) {}

DieSelectChemShockPlus::~DieSelectChemShockPlus() = default;

bool DieSelectChemShockPlus::init_(sead::Heap* heap) {
    return DieSelectChemicalPlus::init_(heap);
}

void DieSelectChemShockPlus::enter_(ksys::act::ai::InlineParamPack* params) {
    DieSelectChemicalPlus::enter_(params);
}

void DieSelectChemShockPlus::leave_() {
    DieSelectChemicalPlus::leave_();
}

void DieSelectChemShockPlus::loadParams_() {
    DieSelectChemicalPlus::loadParams_();
}

void DieSelectChemShockPlus::changeToDieState(s32 reaction_type, s32 damage_type, bool sp_hit,
                                              bool silent_kill) {
    if (damage_type >= 6 && damage_type <= 8) {
        changeChild("ショック死");
        return;
    }

    DieSelectChemicalPlus::changeToDieState(reaction_type, damage_type, sp_hit, silent_kill);
}

void DieSelectChemShockPlus::calc_() {
    DieSelectChemicalPlus::calc_();
}

}  // namespace uking::ai
