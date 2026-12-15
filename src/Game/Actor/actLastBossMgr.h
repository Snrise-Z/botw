#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>

#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {
/// Notifies the last boss that the player has died. Currently a no-op in the original game.
void stubbedForLastBoss(const ksys::act::ActorLinkConstDataAccess& accessor);
}  // namespace uking::act

namespace uking {

/// Tracks the actors that take part in the final boss battle: the player, the guardians that
/// have registered themselves, and the last boss itself. For each tracked actor the manager
/// remembers its message transceiver so it can be contacted later.
class LastBossMgr {
    SEAD_SINGLETON_DISPOSER(LastBossMgr)

public:
    LastBossMgr();
    virtual ~LastBossMgr();

    /// Registers an actor as one of the guardians that are tracked by the manager.
    void addActor(ksys::act::Actor* actor);
    void removeActor(ksys::act::Actor* actor);

    /// Registers the actor that is hosting the last boss' AI.
    void registerLastBoss(ksys::act::Actor* actor);
    void unregisterLastBoss(ksys::act::Actor* actor);

    /// Drops the links and transceiver IDs of actors that no longer exist.
    void postCalc();
    /// Notifies the last boss that the player has died.
    void onPlayerDead();

    /// Returns the link to the actor that hosts the last boss' AI.
    ksys::act::BaseProcLink& getLastBossLink() { return mLastBossLink; }

private:
    ksys::act::BaseProcLink mPlayerLink;                                  // 0x28
    sead::SafeArray<ksys::act::BaseProcLink, 32> mGuardianLinks;          // 0x38
    ksys::MesTransceiverId mPlayerTransceiverId;                          // 0x238
    sead::SafeArray<ksys::MesTransceiverId, 32> mGuardianTransceiverIds;  // 0x250
    ksys::act::BaseProcLink mLastBossLink;                                // 0x550
    // Zero-initialised by the constructor and never read by any decompiled function; needed
    // to keep the lock at its original offset.
    u16 _560 = 0;                // 0x560
    uking::act::SpinLock mLock;  // 0x564
};
KSYS_CHECK_SIZE_NX150(LastBossMgr, 0x568);

}  // namespace uking
