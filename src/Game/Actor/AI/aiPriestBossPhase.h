#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "Game/Actor/AI/aiPriestBossMeta.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

/// The index of a Priest Boss phase, in the order the phases are fought in. %Finish is the phase
/// that ends the fight.
SEAD_ENUM(PhaseIndex, First, Second, Third, Fourth, Finish)

class PriestBossPhase : public PriestBossMeta {
    SEAD_RTTI_OVERRIDE(PriestBossPhase, PriestBossMeta)
public:
    explicit PriestBossPhase(const InitArg& arg);
    ~PriestBossPhase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// The bits of mFlags.
    /// - %PhaseEventRequested: the transition demo event of the phase has been requested. It is
    ///   set when the event was
    /// started, or immediately for phases that have no transition event, and cleared again while
    /// the event request is still waiting for the player. While it is set the unit's phase index
    /// is advanced to the next phase.
    /// - %PhaseEventActive: the transition demo event is known to be running; the phase finishes
    ///   as soon as the event ends.
    /// - %PhaseEndReached: the boss's life threshold and the phase end state reported by all
    ///   entry actors have been reached, so the transition event is handled instead of the normal
    ///   calculations.
    /// - %SkipCalc: set by enter_(). The first calc_() clears it and returns without doing
    ///   anything.
    /// - %IsEntered: set by enter_() and cleared by leave_().
    SEAD_ENUM(Flag, PhaseEventRequested, PhaseEventActive, PhaseEndReached, SkipCalc, IsEntered)

    /// Hook for derived phases. No decompiled code calls it.
    virtual void onPhaseTransition() {}

    /// Called when the boss's life has fallen to this phase's transition threshold, before the
    /// phase end state of the unit is recorded.
    virtual void onPhaseLifeThresholdReached() {}

    /// Returns whether the boss's life has fallen to this phase's transition threshold.
    virtual bool isPhaseLifeThresholdReached() const;

    /// Writes the phase's remaining life ratio to @a ratio and returns true. The base phase does
    /// not know its ratio.
    virtual bool getPhaseLifeRatio(f32* ratio) const { return false; }

    /// Returns the index of this phase. The base phase is the phase that ends the fight.
    virtual PhaseIndex getPhaseIndex() const { return PhaseIndex(PhaseIndex::Finish); }

    /// Puts the phase's entry actors to sleep while the transition demo event is prepared.
    virtual void sleepPhaseActors() {}

    /// Picks a new random element (arrow type) name for the boss.
    virtual void updateRandomElementName();

protected:
    /// Starts the transition demo event @a event_name in the context @a context. Phases 0 and 1
    /// only start it once the player has been standing on the ground for long enough.
    bool callEventWhenPlayerGroundedMaybe(const sead::SafeString& event_name,
                                          const sead::SafeString& context);

    /// Returns whether any of the phases' transition demo events is currently active.
    bool isAnyPhaseEventActive();

    /// Searches the boss's awareness sources for a bait item and stores its link in the unit.
    bool findBaitItem();

    /// Re-evaluates whether the entry actor of the current phase has been damaged.
    void updateEntryActorDamageFlag();

    /// Records the phase end state of the unit and sets %Flag::PhaseEndReached once the boss's
    /// life threshold and all entry actors' phase end states have been reported.
    void checkPhaseEndState();

    /// Writes the unit's phase index and life ratio, advancing the phase while the transition
    /// demo event is running.
    void updatePhaseState();

    /// Returns the phase index clamped to the range of the per-phase tables.
    s32 getEventPhaseIndex() const;

    /// Returns the index of the phase that ends the fight.
    static constexpr s32 cEndPhaseIndex = static_cast<s32>(PhaseIndex::Finish);

    // static_param at offset 0x50
    const float* mPercentLifeTransition_s{};
    // static_param at offset 0x58
    const float* mPercentLifePrevious_s{};

    /// Phase state bits, see Flag.
    sead::BitFlag16 mFlags{};  // 0x60

    /// Counts down to the next random element name refresh.
    ksys::Timer mElementNameTimer{30.0f, 30.0f};  // 0x64
    /// Counts down while the player has to stay on the ground before a phase event is started.
    ksys::Timer mPlayerGroundedTimer{5.0f, 5.0f};  // 0x70
};
KSYS_CHECK_SIZE_NX150(PriestBossPhase, 0x80);

}  // namespace uking::ai
