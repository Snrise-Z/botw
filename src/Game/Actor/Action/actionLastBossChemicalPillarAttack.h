#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class LastBossChemicalPillarAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LastBossChemicalPillarAttack, ksys::act::ai::Action)
public:
    explicit LastBossChemicalPillarAttack(const InitArg& arg);
    ~LastBossChemicalPillarAttack() override;

    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// This virtual is part of the original vtable, but it is empty and is neither called nor
    /// overridden anywhere, so the original name and purpose of the hook are unknown.
    virtual void noop() {}

    /// Returns the index of the iron pile the next pillar should be created at.
    virtual s32 getNextIronPileIndex();

private:
    /// The boss has this many iron pile parts, named IronPile0 to IronPile15.
    static constexpr u32 NumIronPiles = 16;

    /// Returns whether none of the boss' iron piles is currently in the calc state without being
    /// held by Magnesis.
    bool hasNoActiveIronPile();

    /// Acquires the actor of the iron pile part with the given @a index into @a accessor.
    void acquireIronPileActor(s32 index, ksys::act::ActorLinkConstDataAccess* accessor);

    // static_param at offset 0x20
    const int* mPillarNum_s{};
    // static_param at offset 0x28
    const float* mAttackEndWait_s{};
    // static_param at offset 0x30
    const float* mCreateInterval_s{};
    // static_param at offset 0x38
    const float* mPillarYOffset_s{};
    // 0x40: number of pillars created so far; set to NumIronPiles to stop creating them
    s32 mPillarCount = 0;
    // 0x44: initialised to NumIronPiles, but nothing in the binary reads it
    s32 mPillarNumMax = 16;
    // 0x48: index of the iron pile that was picked last, or -1
    s32 mLastIronPileIndex = 0;
    // 0x4c: set while the guard shock animation is playing
    bool mIsGuarding = false;
    // 0x4d: only cleared by the constructor; no code in the binary reads or writes it, so its
    // original purpose is unknown
    bool _4d = false;
    // 0x4e: set once the end animation has been requested
    bool mIsEnding = false;
    // 0x50: time left until the next pillar may be created
    ksys::Timer mCreateIntervalTimer;
    // 0x5c: time left before the attack is given up on
    ksys::Timer mWaitTimer;
    // 0x68: rotation towards the player, applied to the character controller
    sead::Matrix33f mRotationMatrix;
};
KSYS_CHECK_SIZE_NX150(LastBossChemicalPillarAttack, 0x90);

}  // namespace uking::action
