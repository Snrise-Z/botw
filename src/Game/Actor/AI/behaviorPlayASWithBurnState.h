#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Plays the "on fire" animations of an actor, following the state of its chemical object.
class PlayASWithBurnState : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayASWithBurnState, ksys::act::ai::Behavior)
public:
    explicit PlayASWithBurnState(const InitArg& arg);
    ~PlayASWithBurnState() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /// The phases of the burn animation; the actor moves through them in order while it is on
    /// fire and back out of them once the fire goes out.
    enum class State : u8 {
        Off = 0,
        TurningOn = 1,
        On = 2,
        TurningOff = 3,
    };

    /// Returns the state the burn animation should move to next.
    State calcNextState();
    /// Applies @a state and starts the animation it calls for.
    void setASForBurnState(s8 state);

    /* 0x28 */ const s32* mTargetIdx{};
    /* 0x30 */ const s32* mSeqBankIdx{};
    /* 0x38 */ sead::SafeString mOnWaitASName;
    /* 0x48 */ sead::SafeString mOnToOffASName;
    /* 0x58 */ sead::SafeString mOffToOnASName;
    /* 0x68 */ State mState{};
};
KSYS_CHECK_SIZE_NX150(PlayASWithBurnState, 0x70);

}  // namespace uking::behavior
