#include "Game/Actor/Action/actionTackleAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

TackleAttack::TackleAttack(const InitArg& arg) : TackleMove(arg) {}

TackleAttack::~TackleAttack() = default;

bool TackleAttack::init_(sead::Heap* heap) {
    return TackleMove::init_(heap);
}

void TackleAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    TackleMove::enter_(params);

    mFlags.reset(Flag::Changeable);
    uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
    enableAttack();
}

void TackleAttack::leave_() {
    disableAttack();
    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);
    TackleMove::leave_();
}

void TackleAttack::loadParams_() {
    TackleMove::loadParams_();
    getStaticParam(&mAtkSensorName_s, "AtkSensorName");
}

void TackleAttack::calc_() {
    TackleMove::calc_();

    if (isFinished() || isFailed())
        return;

    if (shouldFinishOnHit())
        setFinished();
}

void TackleAttack::enableAttack() {
    auto* actor = mActor;
    auto* body =
        actor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkSensorName_s.cstr());
    if (!body)
        return;

    uking::act::addAttackRigidBodyToWorld(body, nullptr);
    uking::act::resetAttackRigidBodyContactLayer(body, actor, nullptr);

    auto* sensor = uking::act::getActorAttackSensor(actor);
    const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 0x2000, 2, attack->mPower.ref(), attack->mImpulseLarge.ref(),
                            attack->mGuardBreakPower.ref() * 6, 1, -1, false, 1, -1);
}

void TackleAttack::disableAttack() {
    auto* body =
        mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkSensorName_s.cstr());
    if (!body)
        return;

    uking::act::removeAttackRigidBodyFromWorld(body);
    uking::act::setBodyContactLayerSensorNoHit(body, nullptr);
}

bool TackleAttack::shouldFinishOnHit() {
    return uking::act::hasAttackInfo(mActor);
}

}  // namespace uking::action
