#include "Game/Actor/Action/actionChemicalElectricWaterBall.h"

#include <math/seadMathCalcCommon.h>

#include <gsys/gsysModel.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLimiter.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

ChemicalElectricWaterBall::ChemicalElectricWaterBall(const InitArg& arg) : ChemicalAttack(arg) {}

ChemicalElectricWaterBall::~ChemicalElectricWaterBall() = default;

bool ChemicalElectricWaterBall::init_(sead::Heap* heap) {
    if (!ChemicalAttack::init_(heap))
        return false;

    *static_cast<ActorLinkEx**>(mChemicalBulletBindActor_a) = &mBulletLink;
    return true;
}

void ChemicalElectricWaterBall::enter_(ksys::act::ai::InlineParamPack* params) {
    ChemicalAttack::enter_(params);

    mDeleteTimer.reset(*mDeleteTime_s);
    mIsModelBound = false;

    if (auto* link = sead::DynamicCast<ActorLinkEx>(
            *static_cast<ActorLinkEx**>(mChemicalBulletBindActor_a))) {
        auto* proc = link->mProcLink.getProc(nullptr, nullptr);
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(proc)) {
            mModelBindInfo.getLink().acquire(actor, false);
            // Call through the base type to keep resetKey a virtual call, as in the original.
            ksys::act::ActorBind& bind = mModelBindInfo;
            bind.resetKey(&bind.getLink());

            sead::Matrix34f mtx;
            if (auto* model = actor->getModel())
                mtx = model->getMatrix();
            else
                mtx = actor->getMtx();
            sead::Matrix34f inv;
            sead::Matrix34CalcCommon<float>::inverse(inv, mtx);
            mModelBindInfo.mOffsetMtx = inv * mActor->getMtx();

            mActor->setModelBindInfo(&mModelBindInfo);
            mIsModelBound = true;
        }
    }

    if (auto* object = mActor->getChemicalObject(0)) {
        object->setScale(1.0f);
        object->setImmune(true);
        mIsChemicalScaleApplied = false;
    }

    if (*mDeleteTime_s >= 0 && !mIsAddedToLimiter) {
        ksys::act::ActorLimiter::instance()
            ->get(ksys::act::ActorLimiter::Category::ElectricWaterBall)
            .addActor(mActor, true);
        mIsAddedToLimiter = true;
    }
}

void ChemicalElectricWaterBall::leave_() {
    mActor->clearModelBindInfo(&mModelBindInfo);
    ChemicalAttack::leave_();
}

void ChemicalElectricWaterBall::loadParams_() {
    ChemicalAttack::loadParams_();
    getStaticParam(&mDeleteTime_s, "DeleteTime");
    getStaticParam(&mTargetScale_s, "TargetScale");
    getStaticParam(&mScaleKeep_s, "ScaleKeep");
    getAITreeVariable(&mChemicalBulletBindActor_a, "ChemicalBulletBindActor");
}

bool ChemicalElectricWaterBall::isPlayerInDamageOrDeathAction() {
    auto* actor = mActor;
    if (!actor)
        return false;
    if (!uking::act::hasAttackInfo(actor))
        return false;

    const s32 num_attack_infos = uking::act::getNumAttackInfo(actor);
    bool result = false;
    for (s32 i = 0; i < num_attack_infos; ++i) {
        auto* info = uking::act::getAttackInfo(actor, i);
        if (info && ksys::act::isPlayerProfile(&info->mProcLink)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&info->mProcLink, &accessor);
            result = uking::act::PlayerBase::isDamageOrDeathActionActiveMaybe(accessor);
            break;
        }
    }

    return result;
}

void ChemicalElectricWaterBall::calc_() {
    const bool player_in_damage_or_death = isPlayerInDamageOrDeathAction();

    if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(mActor)) {
        bullet->mFlags =
            player_in_damage_or_death ? (bullet->mFlags | 0x20) : (bullet->mFlags & ~0x20);
    }

    if (*mDeleteTime_s >= 0) {
        mDeleteTimer.update();
        if (mDeleteTimer.value <= sead::Mathf::epsilon())
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    if (mIsModelBound) {
        auto* bound_actor = mModelBindInfo.getBoundActorMaybe(mActor);
        if (!bound_actor || !bound_actor->isCalc())
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    if (!mIsChemicalScaleApplied) {
        if (auto* object = mActor->getChemicalObject(0))
            object->setElementLevel(object->getElementLevel() * *mTargetScale_s);
        mIsChemicalScaleApplied = true;
    }

    if (*mScaleKeep_s) {
        if (auto* object = mActor->getChemicalObject(0))
            object->setScale(1.0f);
    }
}

s32 ChemicalElectricWaterBall::getAttackPower() {
    return mActor->getParam()->getRes().mGParamList->getAttack()->mPower.ref();
}

s32 ChemicalElectricWaterBall::getAttackPowerForPlayer() {
    return mActor->getParam()->getRes().mGParamList->getAttack()->mPowerForPlayer.ref();
}

u32 ChemicalElectricWaterBall::getAttackAttr() {
    return ChemicalAttack::getAttackAttr() | 0x8;
}

}  // namespace uking::action
