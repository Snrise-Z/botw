#include "Game/Actor/Action/actionDamageField.h"

#include "Game/Actor/actActorObserver.h"
#include "Game/Actor/actCollisionBodyIterator.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

DamageField::DamageField(const InitArg& arg)
    : ksys::act::ai::Action(arg), mSender(&getActor()->getMessageTransceiver()) {
    mSender.mPayload.value = 2;
}

DamageField::~DamageField() = default;

bool DamageField::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DamageField::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!*mIsUseCollisionInfo_s && *mIsChangeRigidWorldMode_s) {
        auto* actor = getActor();
        const sead::SafeString& rigid_set =
            *mRigidSetName_s == 0 ? ksys::act::getStr_Body() :
            *mRigidSetName_s == 1 ? ksys::act::getStr_GeneralSensor() :
                                    sead::SafeString::cEmptyString;

        if (auto* body = actor->findPhysicsBodyByName(rigid_set.cstr(), mRigidBodyName_s.cstr()))
            body->addToWorld();
    }

    mSender.mPayload.value = *mFieldType_s;
    mFlags.set(Flag::Changeable);
}

void DamageField::leave_() {
    if (!*mIsUseCollisionInfo_s && *mIsChangeRigidWorldMode_s) {
        auto* actor = getActor();
        const sead::SafeString& rigid_set =
            *mRigidSetName_s == 0 ? ksys::act::getStr_Body() :
            *mRigidSetName_s == 1 ? ksys::act::getStr_GeneralSensor() :
                                    sead::SafeString::cEmptyString;

        if (auto* body = actor->findPhysicsBodyByName(rigid_set.cstr(), mRigidBodyName_s.cstr()))
            body->removeFromWorld();
    }
}

void DamageField::loadParams_() {
    getStaticParam(&mFieldType_s, "FieldType");
    getStaticParam(&mRigidSetName_s, "RigidSetName");
    getStaticParam(&mIsChangeRigidWorldMode_s, "IsChangeRigidWorldMode");
    getStaticParam(&mIsUseCollisionInfo_s, "IsUseCollisionInfo");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
    getStaticParam(&mCollisionInfoName_s, "CollisionInfoName");
}

void DamageField::calc_() {
    auto* actor = getActor();

    if (*mIsUseCollisionInfo_s) {
        auto* physics = actor->getPhysics();
        if (!physics)
            return;

        sendMessageToContactingActors(
            physics->getCollisionInfo(physics->findCollisionInfo(mCollisionInfoName_s.cstr())));
        return;
    }

    const sead::SafeString& rigid_set = *mRigidSetName_s == 0 ? ksys::act::getStr_Body() :
                                        *mRigidSetName_s == 1 ? ksys::act::getStr_GeneralSensor() :
                                                                sead::SafeString::cEmptyString;

    if (auto* body = actor->findPhysicsBodyByName(rigid_set.cstr(), mRigidBodyName_s.cstr()))
        sendMessageToContactingActors(body->getCollisionInfo());
}

void DamageField::sendMessageToContactingActors(ksys::phys::CollisionInfo* info) {
    if (!info || info->getCollidingBodies().isEmpty())
        return;

    uking::act::CollisionBodyIterator it(info, info->getCollidingBodies().front());
    while (it.body) {
        auto* body = it.body->bodies[1];
        if (body) {
            ksys::act::ActorLinkConstDataAccess accessor;
            uking::act::getCollidedActorMaybe(&accessor, body);
            if (accessor.hasProc())
                mSender.sendMessage(*accessor.getMessageTransceiverId(), true);
        }

        it.body = it.info->getCollidingBodies().next(it.body);
    }
}

}  // namespace uking::action
