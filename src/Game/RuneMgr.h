#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <thread/seadAtomic.h>

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSenderBombRegisterMaybe.h"
#include "Game/Actor/actMessageSenderDetonateSwallowedBomb.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace uking::act {
class Player;
}

namespace uking {

class RuneMgr : public ksys::ActorMessageTransceiver::IHandler {
    // Second, not yet identified polymorphic base (an empty interface).
    u8 _10[0x18 - 0x10];
    RuneMgr();
    SEAD_SINGLETON_DISPOSER(RuneMgr)

public:
    virtual ~RuneMgr();

    /// Marks the currently selected rune as handled.
    void setHandled();

    s32 getCurrentItem();
    bool isBombCooldownActive(s32 index);
    f32 getBombCooldownProgress(s32 index);

    /// Returns whether the selected rune is @a rune and can currently be used.
    bool checkIsSelectedRuneAndCanUse(s32 rune, uking::act::Player* player);

    /// Returns whether @a rune is the rune currently selected in the rune manager.
    bool isSelectedRune(s32 rune);

    /// Returns the actor currently targeted by the active rune, or null if there is none.
    ksys::act::Actor* getRuneTargetActor();

    /// Returns whether the rune manager is in a state that allows the selected rune to be used.
    bool isRuneReady();

    /// Whether the rune scope/aim is currently active; bit 4 of the rune flags.
    bool isScopeActive() const { return (mRuneFlags & 0x10) != 0; }

    class RemoteBombSlotsMaybe : public ksys::MessageTransceiverTxOnly::IHandler {
    public:
        RemoteBombSlotsMaybe();
        ~RemoteBombSlotsMaybe() override;

        void handleAck(const ksys::MessageAck& ack) override;

        void resetRemoteBombs();
        void updateRemoteBombs();
        bool isRemoteBombAlive(s32 index);
        bool detonateRemoteBomb(s32 index);
        void removeRemoteBomb(s32 index);
        f32 getRemoteBombDistance(s32 index, const sead::Vector3f& pos);
        f32 getRemoteBombDirectionAngle(s32 index, const sead::Vector3f& pos);
        void setRemoteBombStateBit(ksys::act::BaseProc* proc, s32 bit, bool on);
        void attachRemoteBombToActor(ksys::act::BaseProc* proc,
                                     const ksys::act::BaseProcLink& link);
        void detachRemoteBomb(ksys::act::BaseProc* proc);

    private:
        static constexpr s32 cNumSlots = 3;

        struct Slot {
            // 0x00
            ksys::act::BaseProcLink mBombLink;
            // 0x10
            ksys::act::BaseProcLink mAttachLink;
            // 0x20
            u8 mState = 0;
            u8 _21[7];
        };
        KSYS_CHECK_SIZE_NX150(Slot, 0x28);

        Slot& getSlot(s32 index) { return mSlots[static_cast<u32>(index) < cNumSlots ? index : 0]; }
        const Slot& getSlot(s32 index) const {
            return mSlots[static_cast<u32>(index) < cNumSlots ? index : 0];
        }

        // 0x08
        Slot mSlots[cNumSlots];
        // 0x80
        ksys::MessageTransceiverTxOnly mTransceiver;
        // 0xd0
        MessageSenderBombRegisterMaybe mBombRegisterSender;
        // 0xf0
        MessageSenderDetonateSwallowedBomb mDetonateSender;
        // 0x118
        act::SpinLock mLock;
    };
    KSYS_CHECK_SIZE_NX150(RemoteBombSlotsMaybe, 0x120);

private:
    int handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

    // TODO: model the rest of the class.
    u8 _38[0x90 - 0x38];  // 0x38
    /// Rune-related state flags. Bit 4 marks the scope as active (see isScopeActive()).
    u8 mRuneFlags = 0;                      // 0x90
    u8 _91[0x2a8 - 0x91];                   // 0x91
    RemoteBombSlotsMaybe mRemoteBombSlots;  // 0x2a8
    u8 _3c8[0x428 - 0x3c8];                 // 0x3c8
};
KSYS_CHECK_SIZE_NX150(RuneMgr, 0x428);

}  // namespace uking
