#include "Game/Actor/Action/actionSiteBossSwordThrowElectricBall.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

// NON_MATCHING: The compiler schedules the speed and parameter initialization differently
// around the vtable and null character loads, before constructing the same three names.
SiteBossSwordThrowElectricBall::SiteBossSwordThrowElectricBall(const InitArg& arg)
    : SiteBossThrowParts(arg) {}

SiteBossSwordThrowElectricBall::~SiteBossSwordThrowElectricBall() = default;

bool SiteBossSwordThrowElectricBall::init_(sead::Heap* heap) {
    if (!SiteBossThrowParts::init_(heap))
        return false;

    mElectricBallNames[0].format("ElectricBall0");
    mElectricBallNames[1].format("ElectricBall1");
    mElectricBallNames[2].format("ElectricBall2");
    return true;
}

void SiteBossSwordThrowElectricBall::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossThrowParts::enter_(params);
    mActor->getMtx().getTranslation(mMoveTarget);
    mMoveTarget += *mMoveOffset_s;
    const f32 max_height = mTargetPos_d->y + mMoveOffset_s->y * 1.5f;
    if (mMoveTarget.y > max_height)
        mMoveTarget.y = max_height;
    mMoveSpeed = 0.0f;
    act::getActorRotationMatrix(&mRotation, mActor);
}

void SiteBossSwordThrowElectricBall::leave_() {
    SiteBossThrowParts::leave_();
    if (!isActorGoingBackToRootAi())
        return;

    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;

    for (const auto& name : mElectricBallNames) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
        ksys::act::acquireActor(&link, &accessor);
        if (accessor.hasProc() && accessor.isStateCalc())
            accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }
}

void SiteBossSwordThrowElectricBall::loadParams_() {
    SiteBossThrowParts::loadParams_();
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
}

void SiteBossSwordThrowElectricBall::calc_() {
    SiteBossThrowParts::calc_();
}

const sead::SafeString& SiteBossSwordThrowElectricBall::getPartsName() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return sead::SafeString::cEmptyString;

    for (const auto& name : mElectricBallNames) {
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
        if (link.hasProc() && !link.hasProcInCalcState())
            return name;
    }
    return mElectricBallNames[0];
}

}  // namespace uking::action
