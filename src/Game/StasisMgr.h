#pragma once

#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <thread/seadCriticalSection.h>

#include <xlink2/xlink2HandleELink.h>

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/StasisMgrPrimaryBase.h"
#include "Game/StasisMgrSecondaryBase.h"
#include "Game/StasisMgrTertiaryBase.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
namespace act {
class Actor;
class BaseProc;
}  // namespace act
namespace map {
struct ObjectLinkArray;
}  // namespace map
}  // namespace ksys

namespace uking::act {
class PlayerBase;
}  // namespace uking::act

namespace uking {

/// The rate at which the stasis-flash colour is blended in.
f32 getStasisFlashRate();

/// Manages the objects affected by the stasis rune.
class StasisMgr : public StasisMgrPrimaryBase,
                  public StasisMgrSecondaryBase,
                  public StasisMgrTertiaryBase {
    SEAD_SINGLETON_DISPOSER(StasisMgr)

public:
    /// A single object the stasis rune is tracking.
    struct TargetEntry {
        ksys::act::BaseProcLink mLink;  // 0x00
        // The stasis damage record; its layout is not modelled yet.
        u8 mDamageRecord[0x298];           // 0x10
        eft::Effect mVectorEffect;         // 0x2a8
        xlink2::HandleELink mTargetELink;  // 0x2c8
        sead::CriticalSection mCs;         // 0x2d8
    };
    KSYS_CHECK_SIZE_NX150(TargetEntry, 0x318);

    virtual ~StasisMgr();

    /// @return the remaining stasis cooldown as a ratio in [0, 1].
    f32 getCooldownRatio();

    /// Acknowledges a message received by the stasis rune's transceiver.
    int handleMessage(const ksys::Message& message) override;

    /// Sets the remaining stasis cooldown.
    void setCooldownTimer(f32 timer) { mCooldownTimer = timer; }

    /// Whether stasis is currently freezing a target.
    bool isActive() const { return mIsActive != 0; }
    /// Whether stasis was freezing a target on the previous frame.
    bool wasActive() const { return mWasActive != 0; }
    const ksys::act::BaseProcLink& getStasisTargetLink() const { return mStasisTargetLink; }

    /// Updates the stasis rune's target selection and the target actor link.
    void updateStasisTarget(uking::act::PlayerBase* player);

    /// Turns stasis on or off for @a actor depending on the rune state.
    void toggleStasisOnActor(ksys::act::Actor* actor);

    /// @return the target effect link of the entry that tracks @a actor, or null.
    xlink2::HandleELink* getTargetELinkForActor(ksys::act::Actor* actor) override;

    /// Sets up the entry that tracks @a actor.
    void initStasisTargetEntry(TargetEntry& entry, ksys::act::Actor* actor);

    /// Handles a message sent by one of the stasis rune's target actors.
    int receiveMessage(ksys::act::Actor* actor, const ksys::Message& message) override;

    /// Sends @a message to @a actor.
    void sendMessageToActor(ksys::act::Actor* actor, s32 message,
                            bool on_processing_thread) override;

    /// Sends @a message to every actor linked to @a links that is not a rope.
    void sendMessageToLinkedNonRopeActors(const ksys::map::ObjectLinkArray& links, s32 message,
                                          bool require_stasis_flag);

    /// @return the stasis damage record that tracks @a proc, or null.
    uking::act::StasisDamageRecord* getStasisDamageRecordByActor(ksys::act::BaseProc* proc);

    /// Clears @a record; called by the damage manager once a stasis blow was applied.
    void clearStasisDamageRecord(uking::act::StasisDamageRecord** record);

    /// Emits the locked vector effect for the entry that owns @a record.
    void emitLockedVectorEffectForRecord(ksys::act::Actor* actor,
                                         uking::act::StasisDamageRecord* record);

    /// Emits the locked trace effect and sets its matrix; @return the slot index or -1.
    s32 emitLockedTraceEffect(const sead::Matrix34f& mtx) override;

    /// Stores @a mtx in the effect of trace slot @a index; returns @a index or -1.
    s32 setLockedTraceEffectMtx(const sead::Matrix34f& mtx, s32 index) override;

    /// Updates the stasis countdown timers and the cooldown.
    void updateStasisCountdown();

    /// Releases all stasis targets; @a send_message also sends the "stasis off" message.
    void releaseAllStasisTargets(bool send_message);

    /// Updates the effects of the entry that tracks @a entry.
    void updateStasisTargetEffects(TargetEntry& entry);

private:
    static constexpr s32 cNumTargets = 16;

public:
    /// Set while the stasis rune is selected and can be used.
    bool mIsStasisRuneActive = false;  // 0x40
    /// Set once stasis was applied to an actor.
    bool mIsStasisApplied = false;  // 0x41
    /// Whether stasis is currently freezing a target.
    bool mIsActive = false;  // 0x42
    /// The previous value of mIsActive, used to detect when stasis is first applied.
    bool mWasActive = false;  // 0x43
    /// Remaining stasis cooldown, reset to 0 when the stasis rune is reset.
    f32 mCooldownTimer = 0.0f;  // 0x44
    /// Remaining duration of the stasis freeze.
    f32 mStasisTimer = 0.0f;  // 0x48
    /// Reset when stasis is applied to an actor.
    s32 mStasisHitCount = 0;  // 0x4c
    /// Duration of the stasis freeze in whole seconds.
    s32 mStasisDuration = 0;  // 0x50
    /// 1 / mStasisDuration, used to compute the freeze progress.
    f32 mStasisTimerScale = 1.0f;  // 0x54
    /// Multiplier applied to the cooldown timer.
    f32 mCooldownRate = 1.0f;  // 0x58
    u8 _5c[0x4] = {};          // 0x5c

    /// The objects the stasis rune is tracking.
    sead::SafeArray<TargetEntry, cNumTargets> mEntries;  // 0x60
    /// The locked trace effects, one per stasis slot.
    xlink2::HandleELink mTraceEffects[cNumTargets];  // 0x31e0

    /// Link to the actor stasis is currently affecting.
    ksys::act::BaseProcLink mStasisTargetLink;   // 0x32e0
    ksys::ActorMessageTransceiver mTransceiver;  // 0x32f0

    /// Actors that were notified that stasis is applied to them.
    sead::PtrArray<ksys::act::Actor> mNotifiedStasisOnActors;  // 0x3348
    ksys::act::Actor* mNotifiedStasisOnActorsBuffer[0x40];     // 0x3358
    /// Actors that were notified that stasis was removed from them.
    sead::PtrArray<ksys::act::Actor> mNotifiedStasisOffActors;  // 0x3558
    ksys::act::Actor* mNotifiedStasisOffActorsBuffer[0x40];     // 0x3568
};

}  // namespace uking
