#include "Game/Actor/Action/actionForkEmitChmFieldByContact.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForkEmitChmFieldByContact::ForkEmitChmFieldByContact(const InitArg& arg)
    : ForkTrgEmitChmFieldBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
ForkEmitChmFieldByContact::~ForkEmitChmFieldByContact() {
    mRigidBodyName_s.~SafeStringBase();
}

bool ForkEmitChmFieldByContact::init_(sead::Heap* heap) {
    return ForkTrgEmitChmFieldBase::init_(heap);
}

void ForkEmitChmFieldByContact::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkTrgEmitChmFieldBase::enter_(params);
}

void ForkEmitChmFieldByContact::leave_() {
    ForkTrgEmitChmFieldBase::leave_();
}

void ForkEmitChmFieldByContact::loadParams_() {
    ForkTrgEmitChmFieldBase::loadParams_();
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

void ForkEmitChmFieldByContact::calc_() {
    ForkTrgEmitChmFieldBase::calc_();
}

// NON_MATCHING: the unused trailing argument of makeMtxFromForwardAndUp is not set up in the
// call; the calls, values and control flow are identical.
bool ForkEmitChmFieldByContact::getEmitMtx(sead::Matrix34f* mtx) {
    if (!uking::ai::checkASAttackEventActive(mActor, nullptr, 0, 0))
        return false;

    auto* body =
        mActor->findPhysicsBodyByName(ksys::act::getStr_Body().cstr(), mRigidBodyName_s.cstr());
    if (!body)
        body = mActor->findPhysicsBodyByName(ksys::act::getStr_EntitySensor().cstr(),
                                             mRigidBodyName_s.cstr());
    if (!body)
        return false;

    sead::Vector3f pos;
    sead::Vector3f normal;
    if (!body->getContactPoint(nullptr, &pos, &normal, nullptr, nullptr, nullptr))
        return false;

    ksys::util::makeMtxFromForwardAndUp(mtx, sead::Vector3f::ez, normal, pos);
    return true;
}

}  // namespace uking::action
