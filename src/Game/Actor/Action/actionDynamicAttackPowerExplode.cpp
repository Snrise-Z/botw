#include "Game/Actor/Action/actionDynamicAttackPowerExplode.h"

#include "Game/Actor/System/actAtkSensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

DynamicAttackPowerExplode::DynamicAttackPowerExplode(const InitArg& arg) : EitherSideExplode(arg) {}

DynamicAttackPowerExplode::~DynamicAttackPowerExplode() = default;

bool DynamicAttackPowerExplode::init_(sead::Heap* heap) {
    return EitherSideExplode::init_(heap);
}

void DynamicAttackPowerExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    EitherSideExplode::enter_(params);
}

void DynamicAttackPowerExplode::leave_() {
    EitherSideExplode::leave_();
}

void DynamicAttackPowerExplode::loadParams_() {
    EitherSideExplode::loadParams_();
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mMinDamage_s, "MinDamage");
    getStaticParam(&mPlayerDamage_s, "PlayerDamage");
}

void DynamicAttackPowerExplode::calc_() {
    EitherSideExplode::calc_();
}

void DynamicAttackPowerExplode::setExplodeAttackParams(uking::act::AtkSensor* sensor) {
    sensor->setAttackParams(
        0.0f, 0x10, getAttackAttr(), getAttackPower(),
        mActor->getParam()->getRes().mGParamList->getAttack()->mImpulse.ref(),
        mActor->getParam()->getRes().mGParamList->getAttack()->mGuardBreakPower.ref(), 0x1e,
        0xffffffff, false, getMinDamage(), getPlayerDamage());
}

s32 DynamicAttackPowerExplode::getAttackPower() {
    return *mAttackPower_s;
}

s32 DynamicAttackPowerExplode::getMinDamage() {
    return *mMinDamage_s;
}

s32 DynamicAttackPowerExplode::getPlayerDamage() {
    return *mPlayerDamage_s;
}

}  // namespace uking::action
