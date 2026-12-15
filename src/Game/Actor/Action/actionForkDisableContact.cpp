#include "Game/Actor/Action/actionForkDisableContact.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadDelegate.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

using ContactFilter = sead::Delegate2RFunc<ksys::phys::RigidBody*, ksys::phys::RigidBody*, bool>;

ForkDisableContact::ForkDisableContact(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkDisableContact::~ForkDisableContact() = default;

// NON_MATCHING: the loop index is strength-reduced to a zero-based byte offset and one extra
// callee-saved base pointer is kept alive across the calls; the lookups and the stores are
// identical.
bool ForkDisableContact::init_(sead::Heap* heap) {
    for (s32 i = 0; i < 5; ++i) {
        const sead::SafeString& name = mRigidBodyName[i];
        auto* body = mActor->findPhysicsBodyByName(ksys::act::getStr_Body().cstr(), name.cstr());
        if (!body)
            body =
                mActor->findPhysicsBodyByName(ksys::act::getStr_EntitySensor().cstr(), name.cstr());

        mBodies[i].mRigidBody = body;
        mBodies[i].mDisabled = true;
    }

    return true;
}

void ForkDisableContact::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

// NON_MATCHING: the last two contact layer comparisons are combined into a select instead of a
// branch; the value that is returned is the same.
bool ForkDisableContact::isContactWithActor(ksys::phys::RigidBody*, ksys::phys::RigidBody* other) {
    const auto layer = other->getContactLayer();
    if (int(layer) == ksys::phys::ContactLayer::EntityGround)
        return false;
    if (int(layer) == ksys::phys::ContactLayer::EntityGroundObject)
        return false;
    if (int(layer) == ksys::phys::ContactLayer::EntityGroundRough)
        return false;
    if (int(layer) == ksys::phys::ContactLayer::EntityGroundSmooth)
        return false;
    if (int(layer) == ksys::phys::ContactLayer::EntityTree)
        return false;
    return layer != ksys::phys::ContactLayer::EntityWater;
}

void ForkDisableContact::leave_() {
    disableActorContactLayers();
}

// NON_MATCHING: the formatted parameter name is built by the library's out-of-line
// SafeString::format() call, whereas the original inlines the print formatter; the strings that
// are built and the parameters that are read are identical.
void ForkDisableContact::loadParams_() {
    getStaticParam(&mRecoverDelayTimeMin_s, "RecoverDelayTimeMin");

    sead::FixedSafeString<64> param_name;
    for (s32 i = 0; i < 5; ++i) {
        param_name.format("RigidBodyName%d", i);
        getStaticParam(&mRigidBodyName[i], param_name);
    }
}

void ForkDisableContact::calc_() {
    if (shouldEnableContacts()) {
        enableContacts();
        mTimer.reset(*mRecoverDelayTimeMin_s);
        return;
    }

    if (shouldKeepContactsEnabled())
        return;

    if (!(mTimer.value <= sead::Mathf::epsilon()))
        mTimer.update();
    else
        disableContacts();
}

void ForkDisableContact::enableContacts() {
    for (s32 i = 0; i < 5; ++i) {
        if (auto* body = mBodies[i].mRigidBody) {
            body->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
            body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
            body->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
        }
        mBodies[i].mDisabled = false;
    }
}

void ForkDisableContact::disableContacts() {
    for (s32 i = 0; i < 5; ++i) {
        auto* body = mBodies[i].mRigidBody;
        if (!body || mBodies[i].mDisabled)
            continue;

        ContactFilter filter(&isContactWithActor);
        if (ksys::phys::findCollidingBody(body, nullptr, &filter)) {
            mBodies[i].mDisabled = false;
        } else {
            body->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            body->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
            body->disableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
            body->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
            mBodies[i].mDisabled = true;
        }
    }
}

void ForkDisableContact::disableActorContactLayers() {
    for (s32 i = 0; i < 5; ++i) {
        auto* body = mBodies[i].mRigidBody;
        if (!body || mBodies[i].mDisabled)
            continue;

        body->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        body->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
        body->disableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
        body->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
        mBodies[i].mDisabled = true;
    }
}

}  // namespace uking::action
