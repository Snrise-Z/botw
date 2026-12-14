#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Returns whether the given actor is an "ActorObserverTag" that is watching an NPC.
/// The body (0x7100e27750) has not been decompiled yet; only its signature is known.
bool isActorObserverTagWatchingNpc(ksys::act::Actor* actor);

/// Actor that manages the actors placed in an area (spawning them and tracking their state).
class AreaManagement : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaManagement, ksys::act::Actor)
public:
    explicit AreaManagement(const CreateArg& arg);
    ~AreaManagement() override;

    void onEnterCalcInit() override;
    void onJobPush2_(ksys::act::JobType type) override;
    void postSensorCalc() override;
    int getCalcTiming() override;

    static AreaManagement* construct(const CreateArg& arg, sead::Heap* heap);

    /// Number of AreaCol links whose spawn has not been skipped; recomputed on every Calc2 job.
    // 0x83c
    s32 mNumSpawnableActors = 0;
    /// Countdown used to periodically refresh the managed area actors while an observer tag is
    /// being watched.
    // 0x840
    u8 mWaitTimer = 0;
    /// Whether one of the managed area actors currently has a collision contact.
    // 0x841
    bool mHasContact = false;
    /// Set while the actor is an "ActorObserverTag" that is watching an NPC.
    // 0x842
    bool mIsWatchingNpc = false;
    /// Set once the actor's spawn job has run.
    // 0x843
    bool mIsSpawned = false;
};
KSYS_CHECK_SIZE_NX150(AreaManagement, 0x848);

}  // namespace uking::act
