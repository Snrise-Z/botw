#include "Game/Actor/Action/actionAirOctaReactionKorog.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

AirOctaReactionKorog::AirOctaReactionKorog(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AirOctaReactionKorog::~AirOctaReactionKorog() = default;

bool AirOctaReactionKorog::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AirOctaReactionKorog::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::act::getActorRotationMatrix(&mRotation, mActor);
    playAS(mAS_s.cstr(), false, 0, 0, -1.0f);

    if (auto* damage_mgr = uking::act::getDamageMgrDerived(mActor))
        damage_mgr->getDamageDirection(&mPushDir);
    else
        mPushDir.set(sead::Vector3f::ez);

    // applyPushImpulse() negates this direction before applying it, so store the negation of the
    // damage direction.
    mPushDir = -mPushDir;
}

void AirOctaReactionKorog::leave_() {
    ksys::act::ai::Action::leave_();
}

void AirOctaReactionKorog::loadParams_() {
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAS_s, "AS");
}

void AirOctaReactionKorog::applyPushImpulse() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    sead::Vector3f dir = -mPushDir;
    dir.normalize();
    dir *= body->getMass();
    dir *= *mSpeed_s;
    body->applyLinearImpulse(dir);
}

// NON_MATCHING: codegen only. The two end-state checks are laid out in the opposite order (the
// branch that finishes the action is kept out of line at the end of the function here, the branch
// that sets the changeable flag in the original) and the register allocation differs.
void AirOctaReactionKorog::calc_() {
    applyPushImpulse();

    // The reaction only continues while the actor's chemical element is still changing;
    // otherwise there is nothing left to react to.
    auto* chemical = mActor->getChemicalObject(0);
    if (!chemical ||
        (chemical->getStateFlags() & ksys::chm::Object::StateFlag_ElementChanging) == 0)
        setFinished();

    if (isFinishedAS(0, 0)) {
        if (*mEndState_s == 1)
            setFinished();
        else if (*mEndState_s == 2)
            mFlags.set(Flag::Changeable);
    }
}

}  // namespace uking::action
