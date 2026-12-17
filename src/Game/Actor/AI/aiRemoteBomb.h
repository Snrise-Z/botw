#pragma once

#include "Game/Actor/AI/aiMessageReceiverBombRegisterMaybe.h"
#include "Game/Actor/AI/aiMessageReceiverCancelBomb.h"
#include "Game/Actor/AI/aiMessageReceiverDetonateBomb.h"
#include "Game/Actor/AI/aiMessageReceiverGrab.h"
#include "Game/Actor/AI/aiMessageReceiverLifted.h"
#include "Game/RuneMgr.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// AI of the remote bombs (round and square). The AI keeps the bomb registered with the rune
/// manager, and switches to the explosion children once the bomb is detonated.
class RemoteBomb : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemoteBomb, ksys::act::ai::Ai)
public:
    explicit RemoteBomb(const InitArg& arg);
    ~RemoteBomb() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Resets the grab receiver, marks the bomb as invisible and switches to the "爆発予約" child.
    void changeToExplosionReserved();
    /// Resets the grab receiver, marks the bomb as invisible and switches to the "爆発" child.
    void changeToExplodeChild();

    // static_param at offset 0x38
    const float* mWindRatio_s{};
    // static_param at offset 0x40
    sead::SafeString mXLinkKey_s{};
    // aitree_variable at offset 0x50
    bool* mIsIgniteCarriedBomb_a{};

    /// The player's grab attention on the bomb; the bomb is being carried while this is set.
    /* 0x58 */ MessageReceiverGrab mGrab;
    /// Set when the bomb has been told to detonate.
    /* 0x98 */ MessageReceiverDetonateBomb mDetonateBomb;
    /// Set when the bomb has been told to cancel (the bomb is then deleted).
    /* 0xd0 */ MessageReceiverCancelBomb mCancelBomb;
    /// Set when the bomb registered itself with the rune manager; carries the manager's pointer.
    /* 0x108 */ MessageReceiverBombRegisterMaybe mBombRegisterMaybe;
    /// Set when the bomb has been picked up by another actor.
    /* 0x148 */ MessageReceiverLifted mLifted;
    /// Only zero-initialised by the constructor; no function in the binary reads it, so its
    /// purpose is unknown.
    /* 0x190 */ u32 _190{};
    /// The rune manager slots that this bomb is registered with, or null while unregistered.
    /* 0x198 */ uking::RuneMgr::RemoteBombSlotsMaybe* mRemoteBombSlots{};
    /// Set once the bomb's body is keyframed while the bomb is still in the grabbable child;
    /// it is only ever written by calc_().
    /* 0x1a0 */ bool mIsBodyKeyframed{};
};
KSYS_CHECK_SIZE_NX150(RemoteBomb, 0x1a8);

}  // namespace uking::ai
