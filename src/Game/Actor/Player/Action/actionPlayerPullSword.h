#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act::ai {
class ActionBase;
}

namespace uking::action {

/// Searches for the nearest "Weapon_Sword_070" (Master Sword) actor and equips it in the sword
/// slot of the player that belongs to @a action, then marks that slot inactive again.
void equipNearestMasterSword(ksys::act::ai::ActionBase* action);

class PlayerPullSword : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerPullSword, PlayerAction)
public:
    explicit PlayerPullSword(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns whether the action can be changed. The sword pull sequence cannot be interrupted
    /// by another action.
    bool isChangeable() const override;

protected:
    void calc_() override;

private:
    /// The phases of the Master Sword pull action.
    enum State : s8 {
        /// Waiting for the player to press the pull command button.
        WaitForPull = 0,
        /// Playing the pull demo ("Demo300_0-C01-Link-A-1"), one step at a time.
        PullDemo1 = 1,
        /// Playing the pull demo ("Demo300_0-C01-Link-A-2").
        PullDemo2 = 2,
        /// Playing the pull demo ("Demo300_0-C01-Link-A-3").
        PullDemo3 = 3,
        /// Playing the pull demo ("Demo300_0-C01-Link-A-4").
        PullDemo4 = 4,
        /// Playing the pull demo ("Demo300_0-C01-Link-A-5").
        PullDemo5 = 5,
        /// The pull demo has finished.
        Finished = 6,
        /// Playing the demo of the cancelled pull ("Demo300_0-C02-Link-A-0").
        Cancelling = 7,
        /// The pull command was cancelled while waiting for the pull button.
        Cancelled = 8,
        /// The pull failed; waits for the action timer to run out before failing.
        Failing = 9,
        /// The player's life dropped to 0 while the sword was pulled.
        Dead = 10,
    };

    /// Advances the pull timer and checks whether the current phase of the pull has to be aborted.
    /// Called by calc_() while the pull demo is playing.
    void updatePullTimerAndFailure();

    // 0x20: a slot reserved in the static-parameter block below. The constructor zero-initialises
    // it together with the parameters, but no function of this class reads or writes it, so its
    // type and purpose are unknown and it keeps the `_<offset>` convention.
    void* _20{};  // 0x20

    // static_param at offset 0x28
    const float* mLifeDecInterval1_s{};  // 0x28
    // static_param at offset 0x30
    const float* mLifeDecInterval2_s{};  // 0x30
    // static_param at offset 0x38
    const float* mLifeDecInterval3_s{};  // 0x38
    // static_param at offset 0x40
    const float* mLifeDecInterval4_s{};  // 0x40
    // static_param at offset 0x48
    const float* mLifeDecInterval5_s{};  // 0x48
    // static_param at offset 0x50
    const float* mInterruptInterval_s{};  // 0x50
    // 0x58: reserved like @a _20; zero-initialised by the constructor, never read or written.
    void* _58{};  // 0x58
    // static_param at offset 0x60
    const int* mSuccessLife_s{};  // 0x60

    /// The current phase of the action, a State value stored in a single byte.
    u8 mState{};  // 0x68
};
KSYS_CHECK_SIZE_NX150(PlayerPullSword, 0x70);

}  // namespace uking::action
