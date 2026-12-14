#include "Game/Actor/Player/actCarryBoxItemSlot.h"

#include <basis/seadNew.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking {

// NON_MATCHING: pure codegen difference. The stores that initialise the members are emitted in a
// different order, the pair of floats at 0x70 is written with two paired stores instead of one
// doubleword store, and the identity quaternion is built from immediates instead of being read
// from the constant pool. The same fields receive the same values.
CarryBoxItemSlot::CarryBoxItemSlot() = default;

CarryBoxItemSlot::~CarryBoxItemSlot() {
    if (mBodyContactPointInfo) {
        if (mBody)
            mBody->setContactPointInfo(nullptr);
        ksys::phys::ContactPointInfo::free(mBodyContactPointInfo);
        mBodyContactPointInfo = nullptr;
    }

    if (mBodyNode) {
        delete mBodyNode;
        mBodyNode = nullptr;
    }

    if (mBody) {
        delete mBody;
        mBody = nullptr;
    }
}

// NON_MATCHING: pure codegen difference. Initialising the SphereParam and the field assignments
// that follow it are scheduled differently, so the values are kept in a different set of registers;
// the same fields and values are set.
void CarryBoxItemSlot::init(CarriedItemSlots* slots, s32 index, bool is_menu,
                            ksys::phys::SystemGroupHandler* system_group_handler,
                            sead::Heap* heap) {
    mCarriedItemSlots = slots;

    ksys::phys::SphereParam param;
    param.name = is_menu ? "InCarryBoxForMenu" : "InCarryBoxForGame";
    param.mass = 10.0f;
    param.inertia.set(0.4f, 0.4f, 0.4f);
    param.linear_damping = 1.0f;
    param.angular_damping = 1.0f;
    param.contact_layer = ksys::phys::ContactLayer::EntitySmallObject;
    param.no_hit_ground = true;
    param.no_hit_water = true;
    param.system_group_handler = system_group_handler;
    param.radius = 0.1f;
    param.common.material = ksys::phys::Material::Grass;

    mBody = ksys::phys::SphereRigidBody::make(&param, heap);
    mBodyNode = new (heap, 8) sead::TListNode<ksys::phys::RigidBody*>(mBody);
    mBodyContactPointInfo =
        ksys::phys::ContactPointInfo::make(heap, 1, sead::SafeString("CarryBoxItem"), 1, 0, 0);
    mBody->setContactPointInfo(mBodyContactPointInfo);

    mFlags.change(Flag::IsMenu, is_menu);
    mIndex = index;
}

void CarryBoxItemSlot::setActor(ksys::act::Actor* actor, bool is_menu, s32 index) {
    mIndex = index;

    mActorBody = actor->getMainBody();
    mScale = ksys::act::InfoData::instance()->getScale(actor->getName().cstr());

    if (mActorBody)
        mActorContactPointInfo = mActorBody->getContactPointInfo();

    mLink.acquire(actor, false);

    mFlags.makeAllZero();
    mFlags.change(Flag::IsFairy, ksys::act::hasTag(actor, ksys::act::tags::Fairy));
    mFlags.change(Flag::IsTypeInsect, ksys::act::hasTag(actor, ksys::act::tags::TypeInsect));
    mFlags.change(Flag::PutScatter, ksys::act::hasTag(actor, ksys::act::tags::PutScatter));
    mFlags.change(Flag::PutAndFly, ksys::act::hasTag(actor, ksys::act::tags::PutAndFly));
    mFlags.change(Flag::IsMenu, is_menu);

    mBodyContactPointInfo->clearLayers();
}

void CarryBoxItemSlot::removeBodyFromWorld() {
    mBody->setGravityFactor(0.0f);
    mBody->setContactAll();
    mBody->removeFromWorld();
    mFlags.set(Flag::BodyRemovedFromWorld);
}

bool CarryBoxItemSlot::finalizeBodyAndIsFree() {
    mBodyNode->erase();

    if (!mBody)
        return false;

    if (!mBody->removeFromWorldAndResetLinks())
        return false;

    return !mLink.hasProc();
}

void CarryBoxItemSlot::release(bool delete_actor) {
    if (mFlags.isOn(Flag::Released))
        return;

    mBody->removeFromWorld();
    mBodyNode->erase();

    if (delete_actor) {
        mFlags.set(Flag::DeleteLater);
        mBody->removeFromWorld();
        mBodyNode->erase();

        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mLink, &accessor))
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

        mFlags.set(Flag::Released);
        mFlags.set(Flag::DeleteLater);
    }

    mFlags.set(Flag::Released);
}

void CarryBoxItemSlot::releaseAndDeleteActor(bool delete_immediately) {
    mBody->removeFromWorld();
    mBodyNode->erase();

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mLink, &accessor)) {
        if (delete_immediately)
            accessor.deleteEx(ksys::act::BaseProc::DeleteReason::Normal);
        else
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    mFlags.set(Flag::Released);
    mFlags.set(Flag::DeleteLater);
}

bool CarryBoxItemSlot::isActor(ksys::act::BaseProc* proc) const {
    return mLink.hasProcById(proc);
}

bool CarryBoxItemSlot::isActorLink(const ksys::act::BaseProcLink& link) const {
    return mLink == link;
}

bool CarryBoxItemSlot::hasSameActorName(const ksys::act::Actor* actor) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mLink, &accessor))
        return false;

    return accessor.getName() == actor->getName();
}

bool CarryBoxItemSlot::hasSameActorNameAsLink(const ksys::act::BaseProcLink& link) {
    ksys::act::ActorLinkConstDataAccess accessor1;
    ksys::act::ActorLinkConstDataAccess accessor2;

    if (!ksys::act::acquireActor(&mLink, &accessor1))
        return false;

    if (!ksys::act::acquireActor(const_cast<ksys::act::BaseProcLink*>(&link), &accessor2))
        return false;

    return accessor1.getName() == accessor2.getName();
}

void CarryBoxItemSlot::startDemo() {
    mBody->setGravityFactor(0.0f);
    mBody->setContactAll();
    mBody->removeFromWorld();
    mBody->setLinearVelocity(sead::Vector3f::zero);
    mBody->setAngularVelocity(sead::Vector3f::zero);

    mDemoStartTime = sead::GlobalRandom::instance()->getF32() * 20.0f + 10.0f;
    mDemoDuration = sead::GlobalRandom::instance()->getF32() * 20.0f + 50.0f;
}

void CarryBoxItemSlot::sleepActor() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mLink, &accessor) && accessor.isStateCalc())
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

}  // namespace uking
