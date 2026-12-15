#include "Game/Actor/AI/aiKorokPinWheelRoot.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

KorokPinWheelRoot::KorokPinWheelRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// Calling the trivial member destructor explicitly keeps the compiler from folding this into a
// bare tail-call to the base destructor, so the complete-object destructor updates the vtable
// first, exactly like the original.
KorokPinWheelRoot::~KorokPinWheelRoot() {
    mRotSpd.~VFRValue();
}

bool KorokPinWheelRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void KorokPinWheelRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mRotSpd.value = *mRotSpd_s;
    mRotSpd.prev_value = *mRotSpd_s;
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
}

// NON_MATCHING: the compiler hands the division operands out in different registers; the
// computed values and every call are identical.
void KorokPinWheelRoot::calc_() {
    mRotSpd.updateStats();

    sead::Vector3f dir = uking::act::getPlayerPosition() - mActor->getMtx().getTranslation();

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    if (!(dir.x * dir.x + dir.z * dir.z > *mLength_s * *mLength_s)) {
        body->setAngularVelocity(sead::Vector3f::zero);
        return;
    }

    sead::Vector3f up;
    body->getTransform().getBase(up, 1);
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    dir.normalize();

    uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.16f, mRotSpd.value,
                                       mRotSpd.value / 10.0f);
    uking::act::setRigidBodyRotationFromMtx33(&mRotationMtx, body);
}

void KorokPinWheelRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KorokPinWheelRoot::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mLength_s, "Length");
}

}  // namespace uking::ai
