#include "Game/Actor/Camera/actCameraEventMultiTalkTargetMaybe.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::act {

CameraEventMultiTalkTargetMaybe::CameraEventMultiTalkTargetMaybe() = default;

void CameraEventMultiTalkTargetMaybe::setup(const CameraEventMultiTalkTargetInfo& info) {
    mActorSpecify = -1;
    mTargetLink.mProcLink.reset();
    mTargetLink.mIndex = -1;
    mTargetLink.mType = 0;
    mState = 0;

    if (info.mActorSpecify) {
        const s32 type = *info.mActorSpecify;
        mActorSpecify = static_cast<u32>(type + 1) < 6 ? type : -1;
        mName = info.mName;
        mUniqueName = info.mUniqueName;
    }
}

// NON_MATCHING: the compiler assigns different stack slots and registers to the local
// target/link and the temporary matrix, so the matrix/translation copy is scheduled slightly
// differently; the operations performed are identical.
void CameraEventMultiTalkTargetMaybe::findAndUpdate(Camera* camera) {
    CameraTargetLink target;
    CameraTargetLinkMaybe link;
    findEventCameraTargetByType(camera, mActorSpecify, mName, mUniqueName, &target, &link);

    s32 state;
    if (target.mType == 1) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&target.mProcLink, &accessor);
        if (!setFromActor(&accessor))
            return;
        state = 1;
    } else if (target.mType == 2) {
        if (!target.mObject)
            return;

        sead::Matrix34f mtx = sead::Matrix34f::ident;
        if (!ksys::act::getMapObjectMtx(target.mObject, &mtx))
            return;
        if (isInvalidMtx(mtx))
            return;

        mMtx = mtx;
        mPos.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
        mField = mPos;
        state = 2;
    } else {
        return;
    }

    mState = state;
    mTargetLink.mProcLink = link.mProcLink;
    mTargetLink.mIndex = link.mIndex;
    mTargetLink.mType = link.mType;
}

// NON_MATCHING: the compiler assigns different stack slots and registers to the local target and
// the temporary matrix (and keeps the resolved target type in a register instead of spilling it),
// so the matrix/translation copy is scheduled slightly differently; the operations performed are
// identical.
void CameraEventMultiTalkTargetMaybe::update() {
    if (!mTargetLink.mType)
        return;

    CameraTargetLink target;
    resolveTargetLink(&mTargetLink, &target);
    if (!target.mType)
        return;

    if (mActorSpecify == 4) {
        if (!target.mObject)
            return;

        if (auto* actor = target.mObject->tryGetActor(false)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            accessor.acquire(actor);
            setFromActor(&accessor);
            return;
        }
    } else if (target.mType == 1) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&target.mProcLink, &accessor);
        setFromActor(&accessor);
        return;
    } else if (target.mType != 2) {
        return;
    }

    if (!target.mObject)
        return;

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    if (!ksys::act::getMapObjectMtx(target.mObject, &mtx))
        return;
    if (isInvalidMtx(mtx))
        return;

    mMtx = mtx;
    mPos.set(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
    mField = mPos;
}

bool CameraEventMultiTalkTargetMaybe::setFromActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor->hasProc())
        return false;

    const sead::Matrix34f& mtx = accessor->getActorMtx();
    if (isInvalidMtx(mtx))
        return false;

    const sead::Vector3f& pre_pos = ksys::act::acc::getPreviousPos2(*accessor);
    if (isInvalidVec(pre_pos))
        return false;

    const sead::Vector3f& field = ksys::act::acc::getField458_Vec3(*accessor);
    if (isInvalidVec(field))
        return false;

    mMtx = mtx;
    mPos = pre_pos;
    mField = field;
    return true;
}

}  // namespace uking::act
