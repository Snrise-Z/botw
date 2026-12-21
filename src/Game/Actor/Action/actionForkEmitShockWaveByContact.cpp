#include "Game/Actor/Action/actionForkEmitShockWaveByContact.h"

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

ForkEmitShockWaveByContact::ForkEmitShockWaveByContact(const InitArg& arg)
    : ForkEmitShockWave(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
ForkEmitShockWaveByContact::~ForkEmitShockWaveByContact() {
    mRigidBodyName_s.~SafeStringBase();
}

bool ForkEmitShockWaveByContact::init_(sead::Heap* heap) {
    return ForkEmitShockWave::init_(heap);
}

void ForkEmitShockWaveByContact::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkEmitShockWave::enter_(params);
}

void ForkEmitShockWaveByContact::leave_() {
    ForkEmitShockWave::leave_();
}

void ForkEmitShockWaveByContact::loadParams_() {
    ForkEmitShockWave::loadParams_();
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

void ForkEmitShockWaveByContact::calc_() {
    ForkEmitShockWave::calc_();
}

// NON_MATCHING: the unused trailing argument of makeMtxFromForwardAndUp is not set up in the
// call; the calls, values and control flow are identical.
bool ForkEmitShockWaveByContact::getEmitMtx(sead::Matrix34f* mtx) {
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
