#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

/// Returns whether a currently active event prevents Wolf Link from being spawned.
bool isEventBlockingWolfLink();

namespace event {
/// Returns whether the event manager is currently running an event.
bool eventMgrHasActiveEvent();
}  // namespace event

/// Manages the Wolf Link amiibo companion.
class WolfLinkMgr {
    WolfLinkMgr();
    SEAD_SINGLETON_DISPOSER(WolfLinkMgr)

public:
    enum class State {
        None = 0,
        Creating = 1,
        Active = 2,
        CreateFailed = 3,
        /// Not referenced by any decompiled code; kept so that Stored keeps its value.
        Unused = 4,
        /// Wolf Link is registered but suppressed because a scripted event is running: the actor
        /// is marked event-blocked and hidden until the event ends (saveWolfLinkStateToGameData /
        /// postCalc).
        EventBlocked = 5,
        Stored = 6,
        WaitingToRecreate = 7,
    };

    virtual ~WolfLinkMgr();

    void init();
    void init_(ksys::gdt::Manager::ReinitEvent* event);

    /// Creates a Wolf Link actor at @a pos facing the player. @a flags selects how Wolf Link's
    /// life is initialised once the actor is created.
    bool requestCreateWolfLink(const sead::Vector3f& pos, u8 flags);
    bool requestCreateWolfLinkFromGameData();
    bool recreateWolfLinkAtCurrentPos(bool flag);
    void respawnStoredWolfLink();
    void storeWolfLink();
    bool saveAndUnregisterWolfLink(uking::act::Enemy* actor, bool flag);
    void saveWolfLinkStateToGameData();

    s32 getWolfLinkLife();
    s32 getWolfLinkMaxLife();
    sead::Vector3f getWolfLinkPos();
    bool isActive() const { return mState == State::Active; }

    /// The target position the next wolf-link warp uses (stored in mRotation).
    sead::Vector3f& getWarpPos() { return mRotation; }
    const ksys::MesTransceiverId& getMsgTransceiverId() const { return mMesTransceiverId; }
    bool isWolfLinkActorFlagSetMaybe();
    bool isRegisteredWolfLinkSpawned();
    bool isRegisteredWolfLinkMissing();

    bool sendWhistleMessageToWolfLink(ksys::act::Actor* actor);

    void postCalc();
    void updateWolfLinkCreationState();
    void initWolfLinkLife(uking::act::Enemy* actor);

private:
    ksys::act::BaseProcLink mProcLink;                                        // 0x28
    ksys::act::BaseProcHandle mProcHandle;                                    // 0x38
    sead::Vector3f mPosition{NAN, NAN, NAN};                                  // 0x48
    sead::Vector3f mRotation{NAN, NAN, NAN};                                  // 0x54
    State mState = State::None;                                               // 0x60
    u8 mFlags = 0;                                                            // 0x64
    ksys::MesTransceiverId mMesTransceiverId;                                 // 0x68
    uking::act::Enemy* mProc = nullptr;                                       // 0x80
    ksys::gdt::Manager::ReinitSignal::Slot mReinitSlot;                       // 0x88
    ksys::gdt::FlagHandle mWolfLinkLifeFlag = ksys::gdt::InvalidHandle;       // 0xf8
    ksys::gdt::FlagHandle mWolfLinkPosFlag = ksys::gdt::InvalidHandle;        // 0xfc
    ksys::gdt::FlagHandle mWolfLinkMaxLifeFlag = ksys::gdt::InvalidHandle;    // 0x100
    ksys::gdt::FlagHandle mWolfLinkDiedTodayFlag = ksys::gdt::InvalidHandle;  // 0x104
};
KSYS_CHECK_SIZE_NX150(WolfLinkMgr, 0x108);

}  // namespace uking
