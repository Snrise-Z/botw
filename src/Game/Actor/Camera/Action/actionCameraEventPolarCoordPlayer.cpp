#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"

#include <prim/seadDelegate.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Event/EventMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

// NON_MATCHING: codegen only. The original merges the zero-initialisation of the target actor
// state arrays into a single memset that also covers the raw storage of the actor links before
// constructing them; this build zeroes each array with plain stores. The initialised values are
// identical.
CameraEventPolarCoordPlayer::CameraEventPolarCoordPlayer(const InitArg& arg)
    : CameraEventPolarCoord(arg) {
    for (auto& mtx : mActorMtx)
        mtx.makeZero();
}

void CameraEventPolarCoordPlayer::initParams() {
    for (s32 i = 0; i < 3; ++i) {
        const s32 idx = getTargetActorIdx(i);
        mTargetActorIdx[i] = static_cast<u32>(idx + 1) < 5 ? static_cast<TargetActorType>(idx) :
                                                             TargetActorType::None;
    }

    for (s32 i = 0; i < 3; ++i) {
        const bool valid = mTargetActorIdx[i] != TargetActorType::None;
        mTargetActorLinkState[i] =
            valid ? TargetActorLinkState::NeedsResolve : TargetActorLinkState::None;
        mTargetActorMtxState[i] = valid ? TargetActorMtxState::Pending : TargetActorMtxState::None;
        mTargetActorLinks[i].reset();
    }
}

bool CameraEventPolarCoordPlayer::canStart() {
    updateTargetLinks();

    if (mTargetActorMtxState[0] == TargetActorMtxState::Pending)
        return false;
    if (mTargetActorMtxState[1] == TargetActorMtxState::Pending)
        return false;
    return mTargetActorMtxState[2] != TargetActorMtxState::Pending;
}

// NON_MATCHING: codegen only. The original tests the link state before the matrix state and goes
// straight to the matrix update when the matrix state is not pending; this build tests the matrix
// state first and reaches the matrix update through the shared link-state test. The conditions,
// the calls and the stored values are identical.
void CameraEventPolarCoordPlayer::updateTargetLinks() {
    for (s32 i = 0; i < 3; ++i) {
        if (mTargetActorMtxState[i] == TargetActorMtxState::None)
            continue;

        // A link whose actor disappeared before its matrix could be computed has to be
        // resolved again.
        if (mTargetActorLinkState[i] == TargetActorLinkState::Resolved &&
            mTargetActorMtxState[i] == TargetActorMtxState::Pending &&
            !mTargetActorLinks[i].hasProc()) {
            mTargetActorLinkState[i] = TargetActorLinkState::NeedsResolve;
        }

        if (mTargetActorLinkState[i] == TargetActorLinkState::NeedsResolve) {
            resolveTargetLink(i);
            if (mTargetActorLinkState[i] == TargetActorLinkState::NeedsResolve)
                continue;
        }

        updateTargetActorMtx(i);
    }
}

void CameraEventPolarCoordPlayer::updateTargetActors() {
    for (s32 i = 0; i < 3; ++i)
        updateTargetActorMtx(i);
}

void CameraEventPolarCoordPlayer::calcActorDir(sead::Vector3f* dir) {
    sead::Vector3f first_pos = sead::Vector3f::zero;
    sead::Vector3f second_pos = sead::Vector3f::zero;
    getFirstActorPos(&first_pos);
    getSecondActorPos(&second_pos);

    const sead::Vector3f actor_dir = second_pos - first_pos;
    uking::act::setPolarCoordFromVector(dir, actor_dir);
}

ksys::act::BaseProcLink* CameraEventPolarCoordPlayer::getIgnoreCollisionActorLink() {
    const s32 idx = getIgnoreCollisionActorIdx();
    return static_cast<u32>(idx) < 3 ? &mTargetActorLinks[idx] : &uking::ai::sEmptyTargetLink;
}

void CameraEventPolarCoordPlayer::resolveTargetLink(s32 index) {
    const s32 idx = getTargetIndex(index);
    switch (mTargetActorIdx[idx]) {
    case TargetActorType::CameraActor: {
        auto& link = mTargetActorLinks[idx];
        link = *ksys::act::getBaseProcLinkForActorOrDummy(getActor());
        break;
    }
    case TargetActorType::Player: {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::acquirePlayerActor_0(&accessor);
        accessor.linkAcquire(&mTargetActorLinks[idx]);
        break;
    }
    case TargetActorType::Speaker:
        if (auto* event_mgr = uking::event::EventMgr::instance()) {
            auto& link = mTargetActorLinks[idx];
            link = event_mgr->getSpeakerLink();
        }
        break;
    case TargetActorType::NamedActor: {
        mSelectedTargetIdx = index;
        sead::Delegate1<CameraEventPolarCoordPlayer, ksys::act::ActorLinkConstDataAccess*>
            actor_delegate(this, &CameraEventPolarCoordPlayer::acquireSelectedTargetLink);
        sead::Delegate1<CameraEventPolarCoordPlayer, ksys::map::Object*> pre_actor_delegate(
            this, &CameraEventPolarCoordPlayer::setSelectedTargetMtxFromPreActor);
        uking::act::findActorOrPreActorByNameNearCamera(
            getActor(), mActorNames[idx], mUniqueNames[idx], &actor_delegate, &pre_actor_delegate);
        break;
    }
    }

    if (mTargetActorLinks[idx].hasProc())
        mTargetActorLinkState[idx] = TargetActorLinkState::Resolved;
}

void CameraEventPolarCoordPlayer::updateTargetActorMtx(s32 index) {
    const s32 idx = getTargetIndex(index);

    if (mTargetActorMtxState[idx] == TargetActorMtxState::Valid && !isRefreshCachedActorMtx())
        return;

    if (mTargetActorLinkState[idx] != TargetActorLinkState::Resolved)
        return;

    if (!mTargetActorLinks[idx].hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mTargetActorLinks[idx], &accessor);

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    if (!uking::act::isInvalidMtx(mtx)) {
        mActorMtx[idx] = mtx;
        mTargetActorMtxState[idx] = TargetActorMtxState::Valid;
    }
}

void CameraEventPolarCoordPlayer::acquireSelectedTargetLink(
    ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor || !accessor->hasProc())
        return;

    accessor->linkAcquire(&mTargetActorLinks[getTargetIndex(mSelectedTargetIdx)]);
}

void CameraEventPolarCoordPlayer::setSelectedTargetMtxFromPreActor(ksys::map::Object* object) {
    if (!object)
        return;

    const sead::Vector3f rotate = object->getRotate();
    const sead::Vector3f translate = object->getTranslate();
    sead::Matrix34f mtx;
    mtx.makeRT(rotate, translate);
    if (uking::act::isInvalidMtx(mtx))
        return;

    mActorMtx[getTargetIndex(mSelectedTargetIdx)] = mtx;
    mTargetActorLinkState[getTargetIndex(mSelectedTargetIdx)] = TargetActorLinkState::PreActor;
    mTargetActorMtxState[getTargetIndex(mSelectedTargetIdx)] = TargetActorMtxState::Valid;
}

void CameraEventPolarCoordPlayer::getFirstActorPos(sead::Vector3f* out) {}

void CameraEventPolarCoordPlayer::getSecondActorPos(sead::Vector3f* out) {}

s32 CameraEventPolarCoordPlayer::getTargetActorIdx(s32 index) {
    return -1;
}

s32 CameraEventPolarCoordPlayer::getIgnoreCollisionActorIdx() {
    return -1;
}

bool CameraEventPolarCoordPlayer::isRefreshCachedActorMtx() {
    return false;
}

}  // namespace uking::action
