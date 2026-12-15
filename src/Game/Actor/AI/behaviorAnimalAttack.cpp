#include "Game/Actor/AI/behaviorAnimalAttack.h"

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASEvent.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::behavior {

AnimalAttack::AnimalAttack(const InitArg& arg) : Behavior(arg) {}

AnimalAttack::~AnimalAttack() {
    // The explicit member destruction makes this destructor user-provided, which forces the
    // compiler to emit the vtable pointer update that the original destructor performs; the
    // member destruction itself is elided because sead::SafeString is trivial.
    mAtkRigidName.~SafeStringBase();
}

bool AnimalAttack::init_(sead::Heap* heap) {
    return true;
}

void AnimalAttack::enter() {
    auto* actor = mActor;

    mIsAttackBodyEnabled = false;
    uking::act::addAtkBodyToWorldByName(actor, mAtkRigidName, actor->getMtx());

    if (auto* physics = mActor->getPhysics()) {
        auto* group = physics->findBodyGroupByName(uking::act::getStr_Body());
        if (group && group->getRigidBodies().size() >= 1)
            mRigidBody = group->getRigidBody(0);
    }

    if (*mIsUseASEventAtCollision) {
        uking::act::setAtkBodyNoHitByName(actor, mAtkRigidName, nullptr);
        return;
    }

    if (mRigidBody)
        mRigidBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);

    auto* sensor = uking::act::getActorAttackSensor(actor);
    const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 0x2000, 2, attack->mPower.ref(), 0, 0, 1, -1, false, 1, -1);
}

void AnimalAttack::calc() {
    if (*mIsUseASEventAtCollision)
        updateAttackBodyByASEvent();
}

void AnimalAttack::leave() {
    if (mRigidBody)
        mRigidBody->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);

    uking::act::removeAtkBodyFromWorldByName(mActor, mAtkRigidName);
}

void AnimalAttack::loadParams() {
    getBool(&mIsUseASEventAtCollision, "IsUseASEventAtCollision");
    getString(&mAtkRigidName, "AtkRigidName");
}

// NON_MATCHING: the state machine and every computed value are identical; only the code
// generation differs. The original keeps the AS list and the behaviour flag live across the
// AS-event query in callee-saved registers and retains a redundant re-check of the flag after the
// query, while this build reloads them and eliminates the dead check. This shortens the function.
void AnimalAttack::updateAttackBodyByASEvent() {
    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list)
        return;

    ksys::as::ASEvent event;
    if (mIsAttackBodyEnabled) {
        if (!as_list->x_2(3, &event, &ksys::as::startASCallback8, 0, true)) {
            if (mRigidBody)
                mRigidBody->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            uking::act::setAtkBodyNoHitByName(actor, mAtkRigidName, nullptr);
            mIsAttackBodyEnabled = false;
        }
        return;
    }

    if (!as_list->x_2(3, &event, &ksys::as::startASCallback8, 0, true)) {
        if (mIsAttackBodyEnabled)
            updateAttackBodyByASEvent();
        return;
    }

    u32 attack_attr;
    if (event.mName == "Middle")
        attack_attr = 1;
    else if (event.mName == "Huge")
        attack_attr = 4;
    else
        attack_attr = 2;

    if (mRigidBody)
        mRigidBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);

    auto* sensor = uking::act::getActorAttackSensor(actor);
    const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
    sensor->setAttackParams(0.0f, 0x2000, attack_attr, attack->mPower.ref(), 0, 0, 1, -1, false, 1,
                            -1);

    uking::act::addAtkBodyToWorldByName(actor, mAtkRigidName, actor->getMtx());
    uking::act::enableAtkSensorBodyByName(actor, mAtkRigidName, nullptr);
    mIsAttackBodyEnabled = true;
}

}  // namespace uking::behavior
