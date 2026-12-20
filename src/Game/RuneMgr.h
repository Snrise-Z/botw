#pragma once

#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>

#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSenderBombRegisterMaybe.h"
#include "Game/Actor/actMessageSenderDetonateSwallowedBomb.h"
#include "Game/RuneMgr_UnknownBase2.h"
#include "Game/Screen.h"
#include "Game/UI/uiDurationTimer.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace uking::act {
class PlayerBase;
}

namespace uking::ui {
class StaminaGaugePart;
}

namespace uking {

/// Restores the saved rune selection when the stage is unloaded.
void stageUnloadLoadSaveRuneInfo();

/// Manages the runes the player can use: the rune selection, the rune state changes, the rune
/// screen that is registered with the graphics manager and the remote bombs.
class RuneMgr : public ksys::ActorMessageTransceiver::IHandler, public RuneMgr_UnknownBase2 {
    RuneMgr();
    SEAD_SINGLETON_DISPOSER(RuneMgr)

public:
    virtual ~RuneMgr();

    /// Whether the rune's on-screen display is active.
    bool isRuneReady();

    /// Marks the currently selected rune as handled.
    void setHandled();

    /// Requests that the usability of the selected rune be re-evaluated.
    void requestCanUseRuneCheck();
    /// Requests that the scope be opened.
    void requestScope();
    /// Requests that the scope be opened for the telescope startup action.
    void requestScopeStartup();
    /// Requests that the rune be put away.
    void requestPutAway();
    /// Requests that the scope be closed, e.g. because a weapon is being equipped.
    void requestScopeCancel();

    s32 getCurrentItem();
    void setCurrentItem(s32 item);
    bool isBombCooldownActive(s32 index);
    f32 getBombCooldownProgress(s32 index);

    /// Returns whether @a rune is the rune currently selected in the rune manager.
    bool isSelectedRune(s32 rune);
    /// Returns whether @a rune can currently be used by @a player.
    bool checkCanUseRune(s32 rune, uking::act::PlayerBase* player);
    /// Returns whether the selected rune is @a rune and can currently be used.
    bool checkIsSelectedRuneAndCanUse(s32 rune, uking::act::PlayerBase* player);

    /// Sets the rune selection from the player's equipped item type in the game data.
    void initRuneSelectionFromPlayerEquipItemType();

    /// Returns the actor currently targeted by the active rune, or null if there is none.
    ksys::act::Actor* getRuneTargetActor();
    /// Restores the rune selection and the rune state from the game data.
    void updateFromGameData();

    /// Applies the scope (camera rune) screen state that matches @a item_type.
    /// @param wants_scope   whether the scope screen should be opened
    /// @param force_close   whether the scope and its graphics state must be closed
    void applyScopeCameraScreenState(bool wants_scope, s32 item_type, bool force_close);

    /// Updates the delayed rune target selection.
    void updateDelayItemSelect();

    /// Resets the remote bomb slots.
    void resetRemoteBombs();
    /// Updates the remote bomb slots.
    void updateRemoteBombs();
    /// Spawns a remote bomb and returns the created actor, or null if spawning failed.
    ksys::act::Actor* spawnBomb(u8 index, const sead::Matrix34f& mtx, s32 bomb_type,
                                bool sleep_after_init);
    /// Detonates the remote bomb in slot @a index.
    bool detonateRemoteBomb(u8 index);
    /// Removes the remote bomb in slot @a index.
    void removeRemoteBomb(u8 index);
    /// Returns the direction angle from @a actor's position to the remote bomb in slot @a index.
    f32 getRemoteBombDirectionAngleFromActor(u8 index, ksys::act::Actor* actor);
    /// Returns whether the remote bomb in slot @a index is alive.
    bool isRemoteBombAlive(u8 index);
    /// Returns whether the remote bomb in slot @a index is about to explode.
    bool isRemoteBombExploding(u8 index);

    /// Sets both bomb cooldown timers to (almost) zero, ending the cooldown.
    void initTimerDurations();
    /// Updates the remote bomb states, the cooldown timers and the out-of-range removal.
    void updateRemoteBombStates(uking::act::PlayerBase* player);

    /// Cancels the rune's active state and applies the resulting state change.
    void cancelRuneActiveState(uking::act::PlayerBase* player);
    /// Handles the rune's state requests and the change of the selected rune.
    void updateSelectedRune(uking::act::PlayerBase* player);
    /// Cancels the scope state and applies the resulting state change.
    void cancelRuneScopeState(uking::act::PlayerBase* player);
    /// Applies the rune state change caused by switching from @a old_item to @a new_item.
    void applyRuneStateChange(s32 new_item, s32 old_item);

    /// Whether the rune is active (aiming); bit 4 of the state flags.
    bool isScopeActive() const { return (mStateFlags & RuneActive) != 0; }

    /// @return whether the telescope scope is currently active.
    bool isTelescopeActive() const { return (mStateFlags & TelescopeActive) != 0; }

    /// Whether the rune was put away; bit 2 of the event flags.
    bool isRunePutAway() const { return (mEventFlags & RunePutAway) != 0; }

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
        friend class RuneMgr;
        friend ksys::act::Actor* doSpawnRemoteBomb(RemoteBombSlotsMaybe* slots, s32 index,
                                                   const sead::Matrix34f& mtx, s32 bomb_type,
                                                   bool sleep_after_init);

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
    friend class ui::StaminaGaugePart;

    int handleMessage(const ksys::Message& message) override;

    /// Bits of mStateFlags (0x90).
    enum StateFlag : u32 {
        /// Unknown; cleared together with the rune active state.
        StateFlag0 = 1 << 0,
        /// The rune active state was cancelled.
        RuneActiveCancelled = 1 << 1,
        /// The remote bomb in slot 0 is alive.
        RemoteBomb0Alive = 1 << 2,
        /// The remote bomb in slot 1 is alive.
        RemoteBomb1Alive = 1 << 3,
        /// The rune is active (aiming); see isScopeActive().
        RuneActive = 1 << 4,
        /// The telescope scope is active.
        TelescopeActive = 1 << 5,
        /// The rune state change was applied for the current frame.
        StateChangeApplied = 1 << 6,
        /// A delayed rune target selection is pending.
        DelayedSelectPending = 1 << 7,
        /// The delayed rune target selection timer is running.
        DelayedSelectTimerRunning = 1 << 8,
    };

    /// Bits of mEventFlags (0x94); cleared when the selected item changes.
    enum EventFlag : u32 {
        /// The selected rune can be used.
        RuneCanBeUsed = 1 << 0,
        EventFlag1 = 1 << 1,
        /// The rune was put away.
        RunePutAway = 1 << 2,
        /// The remote bomb in slot 0 changed state.
        RemoteBomb0StateChanged = 1 << 3,
        /// The remote bomb in slot 1 changed state.
        RemoteBomb1StateChanged = 1 << 4,
        /// The rune active state was cancelled.
        RuneActiveStateCancelled = 1 << 5,
        /// The selected item changed.
        ItemChanged = 1 << 6,
        /// The telescope scope state was cancelled.
        TelescopeScopeCancelled = 1 << 7,
    };

    static constexpr s32 cNumBombs = 2;

    ui::DurationTimer& getBombCooldownTimer(s32 index) {
        return mBombCooldownTimers[static_cast<u32>(index) < cNumBombs ? index : 0];
    }
    const ui::DurationTimer& getBombCooldownTimer(s32 index) const {
        return mBombCooldownTimers[static_cast<u32>(index) < cNumBombs ? index : 0];
    }

    /// Clears the rune active state and records that it was cancelled.
    void clearRuneActiveState() {
        if (ksys::gdt::getFlag_ItemLockStartUp_Demo())
            return;
        if (mStateFlags & RuneActive)
            mEventFlags |= RuneActiveStateCancelled;
        mEventFlags &= ~(RuneCanBeUsed | EventFlag1 | RunePutAway);
        mStateFlags =
            (mStateFlags & ~(StateFlag0 | RuneActiveCancelled | RuneActive)) | RuneActiveCancelled;
    }

    /// Clears the telescope scope state and records that it was cancelled.
    void clearTelescopeScopeState() {
        if (ksys::gdt::getFlag_ItemLockStartUp_Demo())
            return;
        if (mStateFlags & TelescopeActive)
            mEventFlags |= TelescopeScopeCancelled;
        mStateFlags &= ~TelescopeActive;
    }

    // 0x38: transceiver for the messages sent to the rune's target actors.
    ksys::ActorMessageTransceiver mTransceiver;

    // 0x90: rune state flags; see StateFlag.
    u32 mStateFlags = 0;
    // 0x94: one-shot event flags; see EventFlag.
    u32 mEventFlags = 0;

    // 0x98: guards mCanUseRuneCheckRequested.
    sead::CriticalSection mCanUseRuneCheckLock;
    // 0xd8: set when the usability of the selected rune must be re-evaluated.
    bool mCanUseRuneCheckRequested = false;
    // 0xe0: guards mScopeRequested.
    sead::CriticalSection mScopeRequestLock;
    // 0x120: set when the scope was requested to be opened.
    bool mScopeRequested = false;
    // 0x128: guards mHandledRequested.
    sead::CriticalSection mHandledLock;
    // 0x168: set when the selected rune was used and must be marked as handled.
    bool mHandledRequested = false;
    // 0x170: guards mScopeCancelRequested.
    sead::CriticalSection mScopeCancelLock;
    // 0x1b0: set when the scope was requested to be closed.
    bool mScopeCancelRequested = false;
    // 0x1b8: guards mPutAwayRequested.
    sead::CriticalSection mPutAwayLock;
    // 0x1f8: set when the rune was requested to be put away.
    bool mPutAwayRequested = false;

    // 0x200: guards mCurrentItem.
    sead::CriticalSection mCurrentItemLock;
    // 0x240: the item the player has currently selected in the rune selection UI.
    s32 mCurrentItem = 0;
    // 0x244: not accessed by any decompiled function yet.
    u32 _244;
    // 0x248: the item type the rune manager currently applies.
    s32 mItemType = -1;
    // 0x24c: the item type that was applied before mItemType.
    s32 mPrevItemType = -1;

    // 0x250: the rune screen that is registered with the graphics manager.
    Screen mScreen;
    // 0x2a0: the width/height scale of the rune screen.
    sead::Vector2f mScopeScreenScale{};
    // 0x2a8: the remote bomb slots.
    RemoteBombSlotsMaybe mRemoteBombSlots;

    // 0x3c8: the cooldown timers of the two remote bombs (round and square).
    ui::DurationTimer mBombCooldownTimers[cNumBombs];
    // 0x3f8: the current state of the two remote bombs (0 = none, 1 = alive, 2 = exploding).
    s32 mRemoteBombStates[cNumBombs];
    // 0x400: the remote bomb states from the previous update.
    s32 mPrevRemoteBombStates[cNumBombs];
    // 0x408: the actor that the delayed rune target selection picked.
    ksys::act::Actor* mDelayedSelectActor = nullptr;
    // 0x410: the actor the rune currently targets.
    ksys::act::Actor* mRuneTargetActor = nullptr;
    // 0x418: counts down while the delayed rune target selection is pending.
    ksys::Timer mDelaySelectTimer{-1.0f, -1.0f, -1.0f};
};
KSYS_CHECK_SIZE_NX150(RuneMgr, 0x428);

/// Spawns a remote bomb for @a slots. Returns the created actor, or null if spawning failed.
ksys::act::Actor* doSpawnRemoteBomb(RuneMgr::RemoteBombSlotsMaybe* slots, s32 index,
                                    const sead::Matrix34f& mtx, s32 bomb_type,
                                    bool sleep_after_init);

}  // namespace uking
