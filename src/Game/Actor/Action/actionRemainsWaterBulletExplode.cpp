#include "Game/Actor/Action/actionRemainsWaterBulletExplode.h"

#include <gsys/gsysModel.h>

#include "Game/Actor/System/actAtkSensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

RemainsWaterBulletExplode::RemainsWaterBulletExplode(const InitArg& arg) : Explode(arg) {}

RemainsWaterBulletExplode::~RemainsWaterBulletExplode() = default;

bool RemainsWaterBulletExplode::init_(sead::Heap* heap) {
    return Explode::init_(heap);
}

void RemainsWaterBulletExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    Explode::enter_(params);
}

void RemainsWaterBulletExplode::leave_() {
    Explode::leave_();

    auto* actor = mActor;
    if (auto* model = actor->getModel())
        model->getUnits()[0]->mFlags |= gsys::ModelInfo::Visible;

    ksys::act::enableAllAttClients(actor);
}

void RemainsWaterBulletExplode::loadParams_() {
    Explode::loadParams_();
    getStaticParam(&mMaxDamage_s, "MaxDamage");
    getStaticParam(&mMinDamage_s, "MinDamage");
}

void RemainsWaterBulletExplode::setExplodeAttackParams(uking::act::AtkSensor* sensor) {
    if (!sensor)
        return;

    const s32 attack_attr = getAttackAttr();
    const s32 max_damage = *mMaxDamage_s;
    const auto* attack = mActor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 0x10, attack_attr, max_damage, attack->mImpulseLarge.ref(),
                            attack->mGuardBreakPower.ref(), 0x1e, 0xffffffff, false, *mMinDamage_s,
                            0xffffffff);
}

void RemainsWaterBulletExplode::calc_() {
    Explode::calc_();
}

}  // namespace uking::action
