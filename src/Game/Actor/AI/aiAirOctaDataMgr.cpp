#include "Game/Actor/AI/aiAirOctaDataMgr.h"

#include <math/seadMatrixCalcCommon.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking {

AirOctaDataMgr::~AirOctaDataMgr() = default;

// NON_MATCHING: the compiler schedules the fixed-array allocation check and the element copy in a
// different order; the generated code is otherwise the same.
AirOctaDataMgr::AirOctaData& AirOctaDataMgr::AirOctaData::operator=(const AirOctaData& other) {
    mOctaCount = other.mOctaCount;
    mTotalOctaCount = other.mTotalOctaCount;
    mMaxOctaY = other.mMaxOctaY;
    mContactImpulse = other.mContactImpulse;
    mHungActorY = other.mHungActorY;
    mHungActorYDelta = other.mHungActorYDelta;
    mHungActorYOffset = other.mHungActorYOffset;
    mBoardVelocity = other.mBoardVelocity;
    mHasHungActor = other.mHasHungActor;
    mIsInWater = other.mIsInWater;
    mIsUnderwater = other.mIsUnderwater;

    mContactPoints.clear();
    for (s32 i = 0; i < other.mContactPoints.size(); ++i) {
        ContactPoint* point = mContactPoints.emplaceBack();
        *point = *other.mContactPoints.unsafeAt(i);
    }

    return *this;
}

// NON_MATCHING: the compiler eliminates the redundant first write to mGoalPos.y and merges the
// stores to the adjacent mBasePos.z and mGoalPos.x fields; the remaining differences are
// scheduling.
void AirOctaDataMgr::initFromLinks(ksys::act::Actor* actor) {
    if (mFlags & 1)
        return;

    if (auto* obj = ksys::act::findLinkReferenceObj(actor, "", "Manager", nullptr)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        obj->getActorWithAccessor(accessor);
        accessor.linkAcquire(&mBaseProcLink);
    }

    if (auto* obj = ksys::act::findLinkReferenceObj(actor, "", "Board", nullptr)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        obj->getActorWithAccessor(accessor);
        if (accessor.linkAcquire(&mBaseProcLink2)) {
            const sead::Vector3f local_pos = actor->getMtx().getTranslation();
            sead::Matrix34f inv;
            sead::Matrix34CalcCommon<float>::inverse(inv, accessor.getActorMtx());
            mBoardLocalPos = inv * local_pos;
            mBoardYOffset = mBoardLocalPos.y;
            mBoardLocalPos.y = 0;
        }
    }

    const sead::Vector3f pos = actor->getMtx().getTranslation();
    mGoalPos = pos;
    mBasePos.x = pos.x;
    mBasePos.y = pos.y - mBoardYOffset;
    mBasePos.z = pos.z;
    changeOctasYheightMaybe();
    mFlags |= 1;
}

void AirOctaDataMgr::setDataFromMessage(const AirOctaData& data) {
    mData = data;
    mFlags |= 4;
}

AirOctaDataMgr::AirOctaData* AirOctaDataMgr::getAirOctaDataIfEnabled() {
    return (mFlags & 4) ? &mData : nullptr;
}

void AirOctaDataMgr::setPosXZ(float x, float z) {
    mGoalPos.x = x;
    mGoalPos.z = z;
}

void AirOctaDataMgr::changeOctasYheightMaybe() {
    float result = mBasePos.y + mBoardYOffset + mFlyUpOffset + mHeightOffset + mContactHeightOffset;
    mGoalPos.y = result;
}

}  // namespace uking
