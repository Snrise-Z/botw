#include "Game/Actor/Action/actionSiteBossLswordFireBall.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadBitUtil.h>
#include <prim/seadRuntimeTypeInfo.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelUnit.h>

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

SiteBossLswordFireBall::SiteBossLswordFireBall(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SiteBossLswordFireBall::~SiteBossLswordFireBall() = default;

bool SiteBossLswordFireBall::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossLswordFireBall::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mWaitASName_s.isEmpty()) {
        mFlags.reset(Flag::Changeable);
    } else {
        playAS(mWaitASName_s.cstr(), true, 0, 0, -1.0f);
        mFlags.set(Flag::Changeable);
    }

    mTimer.reset(*mAppearInterval_s);
    mHasSpawned = false;
}

void SiteBossLswordFireBall::leave_() {
    ksys::act::ai::Action::leave_();
}

void SiteBossLswordFireBall::loadParams_() {
    getStaticParam(&mAppearInterval_s, "AppearInterval");
    getStaticParam(&mBallAppearOffset_s, "BallAppearOffset");
    getStaticParam(&mFireBallScale_s, "FireBallScale");
    getStaticParam(&mIsShowChildDevice_s, "IsShowChildDevice");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getDynamicParam(&mPartsName_d, "PartsName");
}

void SiteBossLswordFireBall::calc_() {
    mTimer.update();

    if (mActor->getASList()->invokeSequenceCallback(0x37, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true)) {
        mHasSpawned = true;
        spawnFireBallAtWeaponL();
    }

    if (mTimer.value <= sead::Mathf::epsilon()) {
        if (!mHasSpawned)
            spawnFireBallAtWeaponL();
        setFinished();
    }

    if (!*mIsShowChildDevice_s)
        return;

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!boss)
        return;

    auto& child_actors = boss->mChildActors;
    for (s32 i = 0; i < SiteBossChildActors::cNumChildDevices; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&child_actors.mChildDeviceLinks[i], &accessor);
        if (!accessor.isStateCalc()) {
            child_actors.updateChildDeviceCreation(i);
            return;
        }
    }
}

// NON_MATCHING: codegen only. The model unit index is sign-extended and scaled in two steps
// rather than one, and the position addition and the parts actor's matrix load are scheduled at
// different points around the accessor calls; the calls, the values and the resulting matrix are
// identical.
void SiteBossLswordFireBall::spawnFireBallAtWeaponL() {
    if (mPartsName_d.isEmpty())
        return;

    // The original builds this matrix even though its result is not read afterwards.
    sead::Matrix34f dir_mtx;
    ksys::util::makeDirMtx(dir_mtx, sead::Vector3f::ez, sead::Vector3f::ey, sead::Vector3f::zero,
                           false);

    const gsys::BoneAccessKey bone_key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(mActor->getModel()->searchBone("Weapon_L"));
    gsys::ModelUnit* unit = mActor->getModel()->getUnits()[bone_key.model_unit_index]->mModelUnit;

    sead::Matrix34f bone_mtx;
    unit->getBoneWorldMatrix(&bone_mtx, bone_key.bone_index);
    const sead::Vector3f bone_pos = bone_mtx.getTranslation();

    const sead::Vector3f spawn_pos(bone_pos.x, bone_pos.y + *mBallAppearOffset_s, bone_pos.z);
    const sead::Vector3f scale(*mFireBallScale_s, *mFireBallScale_s, *mFireBallScale_s);

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    auto* parts = enemy->getPartsActorList();
    if (!ksys::act::getActorPartsActor(parts, mPartsName_d).hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, mPartsName_d), &accessor);
    if (accessor.isStateSleep()) {
        accessor.setThisActorAsChild(mActor, false);

        sead::Matrix34f mtx = enemy->getMtx();
        mtx.setTranslation(spawn_pos);
        accessor.setProperties(mtx, nullptr, nullptr, &scale, false, 3, -1);
    }
}

}  // namespace uking::action
