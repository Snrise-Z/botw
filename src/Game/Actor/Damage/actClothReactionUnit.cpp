#include "Game/Actor/Damage/actClothReactionUnit.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Damage/actClothReactionDamage.h"
#include "Game/Actor/Damage/actClothReactionPlayerMtx.h"
#include "Game/Actor/Damage/actClothReactionWall.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/Cloth/physClothSet.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

void ClothReactionSubUnit::activate() {
    if (auto* physics = mActor->getPhysics()) {
        if (auto* cloth = physics->getClothSet())
            cloth->enableCollidable(mCollidableName);
    }
    mIsActive = true;
}

inline void ClothReactionSubUnit::disableCollidable() {
    if (auto* physics = mActor->getPhysics()) {
        if (auto* cloth = physics->getClothSet())
            cloth->disableCollidable(mCollidableName);
    }
}

void ClothReactionSubUnit::deactivate() {
    disableCollidable();
    mIsActive = false;
}

void ClothReactionSubUnit::unbindBoneHandle() {
    if (mActor)
        mActor->unbindBoneHandle(&mBoneHandle);
}

void ClothReactionBgGround::deactivate() {
    mHasContact = false;
    ClothReactionSubUnit::deactivate();
}

inline ksys::phys::RigidBody* ClothReactionBgGround::findBgSensorBody() const {
    auto* body = mActor->findPhysicsBodyByName(getStr_EntitySensor().cstr(), "BgSensor");
    if (!body && mActor->getProfile().findIndex("Weapon") != -1)
        body = mActor->getMainBody();
    return body;
}

// NON_MATCHING: the loop setup loads the up-axis address before the slope threshold and
// schedules the spills of the actor position and initial distance differently.
bool ClothReactionBgGround::getBgSensorGroundContact(sead::Vector3f* position,
                                                     sead::Vector3f* normal) {
    auto* body = findBgSensorBody();
    if (!body)
        return false;
    const auto* info = body->getContactPointInfo();
    if (!info)
        return false;

    const auto actor_pos = mActor->getMtx().getTranslation();
    bool found = false;
    f32 min_distance = sead::Mathf::infinity();
    for (auto it = info->begin(), end = info->end(); it != end; ++it) {
        const auto ground_normal = -(*it)->separating_normal;
        if (ground_normal.dot(sead::Vector3f::ey) >= 0.70710677f) {
            const auto point =
                it.getPointPosition(ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
            const auto delta = point - actor_pos;
            if (!found || delta.length() < min_distance) {
                *position = point;
                *normal = ground_normal;
                min_distance = delta.length();
                found = true;
            }
        }
    }
    return found;
}

bool ClothReactionBgGround::shouldSkipCalc() {
    const auto* controller = mActor->getCharacterController();
    const auto* body = findBgSensorBody();
    if (controller || !body || body->isActive())
        return false;

    // The inactive path checks the profile again even if the sensor was found by name.
    mActor->getProfile().findIndex("Weapon");
    return true;
}

void ClothReactionWall::deactivate() {
    mHasContact = false;
    ClothReactionSubUnit::deactivate();
}

void ClothReactionDamage::deactivate() {
    mReacting = false;
    ClothReactionSubUnit::deactivate();
}

void ClothReactionDamage::calc() {
    if (!mReacting)
        return;

    auto mtx = mBoneHandle.getMtx();
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        mReacting = false;
        disableCollidable();
        mtx = sead::Matrix34f::ident;
        mtx.setTranslation(mResetPos);
    } else {
        auto pos = mtx.getTranslation();
        const auto velocity = mLocalVelocity;
        ksys::VFR::add(&pos, velocity);
        mtx.setTranslation(pos);
    }
    mBoneHandle.getMtx() = mtx;
}

inline void ClothReactionPlayerMtx::unbindBoneHandle() {
    if (mActor)
        mActor->unbindBoneHandle(&mBoneHandle);
}

ClothReactionPlayerMtx::~ClothReactionPlayerMtx() {
    unbindBoneHandle();
}

void ClothReactionPlayerMtx::resetBone() {
    if (!mBoneName.isEmpty()) {
        mActor->unbindBoneHandle(&mBoneHandle);
        setBoneHandleNameMaybe(&mBoneHandle, mBoneName);
        mBoneHandle.setApplyToChildren(true);
        mActor->boneHandleStuff(&mBoneHandle, false);
    }
    activate();
}

void ClothReactionPlayerMtx::calc() {
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&PlayerInfo::instance()->getPlayerLink(), &access);
    mBoneHandle.getMtx() = access.getActorMtx();
}

ClothReactionUnit::~ClothReactionUnit() {
    delete mDamage;
    delete mBgGround;
    delete mWall;
    delete mPlayerMtx;
}

void ClothReactionUnit::unbindBoneHandles() {
    if (mDamage)
        mDamage->unbindBoneHandle();
    if (mBgGround)
        mBgGround->unbindBoneHandle();
    if (mWall)
        mWall->unbindBoneHandle();
    if (mPlayerMtx)
        mPlayerMtx->unbindBoneHandle();
}

void ClothReactionUnit::calcGroundUnits() {
    auto* ground = mBgGround;
    if (ground && ground->mIsActive && !ground->shouldSkipCalc())
        ground->calc();
    auto* wall = mWall;
    if (wall && wall->mIsActive && !wall->shouldSkipCalc())
        wall->calc();
}

}  // namespace uking::act
