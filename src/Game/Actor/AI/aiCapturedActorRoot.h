#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class CapturedActorRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CapturedActorRoot, ksys::act::ai::Ai)
public:
    explicit CapturedActorRoot(const InitArg& arg);
    ~CapturedActorRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void applyParams() override;

protected:
    void calc_() override;
    void clearFleeFlagsAndChangeToNormal();

    /// @returns whether the actor should flee from its current target.
    virtual bool shouldFlee();
    /// @returns whether the actor should switch to its death state.
    virtual bool shouldChangeToDeath();
    /// @returns whether the actor should be deleted once it has fled.
    virtual bool shouldDeleteAfterFlee();
    /// Switches to the state used when the actor spawns from a locator.
    virtual void changeToLocatorSpawn();
    /// Switches to the actor's normal idle state.
    virtual void changeToNormal();
    /// Switches to the actor's fleeing state.
    virtual void changeToFlee();
    /// Switches to the actor's death state.
    virtual void changeToDeath();
    /// Switches to the state used when the actor is placed on the ground.
    virtual void changeToOnGround();
    /// Switches to the state used when the player puts the actor down.
    virtual void changeStateOnPlayerPut();
    /// Switches to the state used when the actor is dropped.
    virtual void changeStateOnDrop();
    /// Switches to the state used after the actor thaws out.
    virtual void changeToThawed();

    // FIXME: remove this
    u8 pad_0x38[0x30];
    // static_param at offset 0x68
    const int* mInvalidTgtTimerVal_s{};
    // static_param at offset 0x70
    const int* mInvalidEscapeTimerVal_s{};
    // static_param at offset 0x78
    const bool* mIsDeleteWhenDead_s{};
    // static_param at offset 0x80
    const bool* mIsDeadWhenPut_s{};
    // static_param at offset 0x88
    const bool* mIsEscapeWhenPut_s{};
    // static_param at offset 0x90
    const bool* mIsDeadWhenDrop_s{};
    // map_unit_param at offset 0x98
    const bool* mIsPlayerPut_m{};
    // map_unit_param at offset 0xa0
    const bool* mIsLocatorCreate_m{};
    // map_unit_param at offset 0xa8
    const bool* mIsCreateDead_m{};
    // aitree_variable at offset 0xb0
    bool* mIsDrop_a{};
    /* 0xb8 */ sead::Vector3f mFleeFromPos;
    /* 0xc4 */ ksys::Timer mInvalidTargetTimer;
    /* 0xd0 */ ksys::Timer mHitFilterTimer;
    /* 0xdc */ f32 mFleeCooldown{};
    /* 0xe0 */ s32 mFleeCooldownMin{};
    /* 0xe4 */ s32 mFleeCooldownMax{};
    /* 0xe8 */ ksys::Timer mDeleteTimer;
    // 0xf4
    bool mIsLocatorSpawn{};
    // 0xf5
    bool mIsFrozen{};
    // 0xf6
    bool mIsAmiibo{};
};
KSYS_CHECK_SIZE_NX150(CapturedActorRoot, 0xf8);

}  // namespace uking::ai
