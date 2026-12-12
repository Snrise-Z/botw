#include "Game/Actor/actLastBossMgr.h"

#include <prim/seadScopedLock.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking {

namespace {

/// The value that a transceiver ID is reset to once the actor it referred to no longer exists.
/// The original game reads it from a large block of shared default values; only the ID that is
/// at offset 0x148 is used by the manager, so the preceding bytes are reserved.
struct DefaultTransceiverId {
    u8 _0[0x148];
    ksys::MesTransceiverId id{};
};
DefaultTransceiverId sDefaultTransceiverId;

}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(LastBossMgr)

// NON_MATCHING: the original value-initialises the link and transceiver-ID arrays before it
// constructs them, which makes it emit zero-fill memsets; clang does not emit those because the
// default-initialised arrays overwrite every byte afterwards anyway. The member order, the
// out-of-line SafeArray constructor call and all reset values match, but the register that holds
// the reset value differs as a result.
LastBossMgr::LastBossMgr() = default;

LastBossMgr::~LastBossMgr() {
    mPlayerLink.reset();
    mPlayerTransceiverId = sDefaultTransceiverId.id;

    for (u32 i = 0; i < 32; ++i) {
        mGuardianLinks[i].reset();
        mGuardianTransceiverIds[i] = sDefaultTransceiverId.id;
    }
}

void LastBossMgr::addActor(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mLock);

    for (u32 i = 0; i < 32; ++i) {
        if (!mGuardianLinks[i].hasProc()) {
            mGuardianLinks[i].acquire(actor, false);
            mGuardianTransceiverIds[i] = *actor->getMesTransceiverId();
            break;
        }
    }
}

void LastBossMgr::removeActor(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mLock);

    for (u32 i = 0; i < 32; ++i) {
        if (mGuardianLinks[i].hasProc() && mGuardianLinks[i].hasProcById(actor)) {
            mGuardianLinks[i].reset();
            mGuardianTransceiverIds[i] = sDefaultTransceiverId.id;
            break;
        }
    }
}

void LastBossMgr::registerLastBoss(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mLock);

    if (!mLastBossLink.hasProc())
        mLastBossLink.acquire(actor, false);
}

void LastBossMgr::unregisterLastBoss(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mLock);

    if (mLastBossLink.hasProc() && mLastBossLink.hasProcById(actor))
        mLastBossLink.reset();
}

void LastBossMgr::postCalc() {
    if (!mPlayerLink.hasProc())
        mPlayerTransceiverId = sDefaultTransceiverId.id;

    for (u32 i = 0; i < 32; ++i) {
        if (!mGuardianLinks[i].hasProc())
            mGuardianTransceiverIds[i] = sDefaultTransceiverId.id;
    }
}

void LastBossMgr::onPlayerDead() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mLastBossLink, &accessor);
    act::stubbedForLastBoss(accessor);
}

}  // namespace uking
