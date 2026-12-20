#include "Game/Actor/AI/aiPriestBossPhase.h"

#include <prim/seadBitFlag.h>
#include "Game/Actor/actPriestBossMetaAIUnit.h"

namespace uking::ai {

namespace {

/// The number of phases, including the phase that ends the fight.
constexpr s32 cNumPhases = 5;

}  // namespace

PriestBossPhase::PriestBossPhase(const InitArg& arg) : PriestBossMeta(arg) {}

PriestBossPhase::~PriestBossPhase() = default;

bool PriestBossPhase::init_(sead::Heap* heap) {
    return PriestBossMeta::init_(heap);
}

// NON_MATCHING: the compiler gives the two bit-index temporaries of the flag setup different
// stack slots and emits the (commutative) operands of the OR ending it in the opposite order.
void PriestBossPhase::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossMeta::enter_(params);

    mFlags = sead::BitFlag16::makeMask(Flag(Flag::IsEntered)) |
             sead::BitFlag16::makeMask(Flag(Flag::SkipCalc));

    const PhaseIndex phase = getPhaseIndex();
    const f32 previous_life_ratio = *mPercentLifePrevious_s;

    auto* unit = getPriestBossMetaAIUnit();
    unit->mPhase = phase.value();
    unit->mLifeRatio = previous_life_ratio;
    if (unit->mStatePhase == cEndPhaseIndex)
        unit->mStatePhase = phase.value();

    mPlayerGroundedTimer.value = 5.0f;
    mPlayerGroundedTimer.previous_value = 5.0f;
}

void PriestBossPhase::leave_() {
    PriestBossMeta::leave_();
    mFlags.resetBit(Flag(Flag::IsEntered));
}

void PriestBossPhase::loadParams_() {
    PriestBossMeta::loadParams_();
    getStaticParam(&mPercentLifeTransition_s, "PercentLifeTransition");
    getStaticParam(&mPercentLifePrevious_s, "PercentLifePrevious");
}

/// Returns the phase index clamped to the range of the per-phase tables.
s32 PriestBossPhase::getEventPhaseIndex() const {
    const s32 phase = getPhaseIndex();
    return static_cast<u32>(phase) < static_cast<u32>(cNumPhases) ? phase : 0;
}

bool PriestBossPhase::isPhaseLifeThresholdReached() const {
    return *mMetaAILife_a <= static_cast<s32>(*mMetaAIMaxLife_a * *mPercentLifeTransition_s);
}

// NON_MATCHING: the compiler gives the flag temporary a different stack slot and emits the
// (commutative) operands of the OR setting the flag bit in the opposite order.
void PriestBossPhase::checkPhaseEndState() {
    auto* unit = getPriestBossMetaAIUnit();
    if (!unit)
        return;

    if (!unit->mPhaseEndState[getEventPhaseIndex()].life_threshold_reached) {
        if (isPhaseLifeThresholdReached()) {
            onPhaseLifeThresholdReached();

            auto& state = unit->mPhaseEndState[getEventPhaseIndex()];
            state.life_threshold_reached = 1;
            state.message_received = 0;
            state.message_count = 0;
        }
        return;
    }

    const auto& state = unit->mPhaseEndState[getEventPhaseIndex()];
    if (state.life_threshold_reached && state.message_received && !state.message_count)
        mFlags.setBit(Flag(Flag::PhaseEndReached));
}

// NON_MATCHING: the compiler picks different stack slots for the phase index temporary and the
// life ratio out parameter, and it drops the redundant zero-initialisation of the phase index
// local that the original stores before reading the phase index.
void PriestBossPhase::updatePhaseState() {
    PhaseIndex index = getPhaseIndex();
    if (mFlags.isOnBit(Flag(Flag::PhaseEventRequested))) {
        // The transition event of the phase has been requested, so the boss advances to the
        // next phase.
        switch (index) {
        case PhaseIndex::First:
            index = PhaseIndex(PhaseIndex::Second);
            break;
        case PhaseIndex::Second:
            index = PhaseIndex(PhaseIndex::Third);
            break;
        case PhaseIndex::Third:
            index = PhaseIndex(PhaseIndex::Fourth);
            break;
        case PhaseIndex::Fourth:
            index = PhaseIndex(PhaseIndex::Finish);
            break;
        default:
            break;
        }
    }

    f32 life_ratio;
    if (!getPhaseLifeRatio(&life_ratio))
        life_ratio = getPriestBossMetaAIUnit()->mLifeRatio;

    auto* unit = getPriestBossMetaAIUnit();
    unit->mPhase = index.value();
    unit->mLifeRatio = life_ratio;
    if (unit->mStatePhase == cEndPhaseIndex)
        unit->mStatePhase = index.value();
}

}  // namespace uking::ai
