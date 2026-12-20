#include "Game/Actor/Action/actionTurnToActorBase.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

TurnToActorBase::TurnToActorBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TurnToActorBase::~TurnToActorBase() = default;

bool TurnToActorBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TurnToActorBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);

    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    // Only actors whose transform is driven by an animation have a root matrix to turn from.
    mHasRootMtx = actor->getAnimDrivenTransform() != nullptr;
    if (mHasRootMtx) {
        if (auto* physics = actor->getPhysics())
            physics->updateMotionTypeRelatedFlags();
        actor->setMotionType(ksys::phys::MotionType::Keyframed, true);
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAnimDrivenTransform);
    }

    as_list->setBone("Root");
}

void TurnToActorBase::leave_() {
    auto* actor = mActor;
    if (auto* as_list = actor->getASList())
        as_list->resetBone();

    if (!mHasRootMtx)
        return;

    if (auto* physics = actor->getPhysics())
        physics->triggerScheduledMotionTypeChange();
    if (auto* cc = actor->getCharacterController())
        cc->setContactNone();
    actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAnimDrivenTransform);
}

void TurnToActorBase::loadParams_() {}

void TurnToActorBase::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    if (mHasRootMtx) {
        if (actor->getAnimDrivenTransform()) {
            sead::Matrix34f mtx;
            sead::Matrix34f anim_mtx;
            as_list->getAnimDrivenMtx(&anim_mtx, true, getASFrame());
            mtx.setMul(getRootMtxMaybe(), anim_mtx);

            auto* cc = actor->getCharacterController();
            auto* body = actor->getMainBody();
            if (cc) {
                cc->setVelocity(sead::Vector3f::zero);
                cc->setAngularVelocity(sead::Vector3f::zero);
                cc->setMtxForWarp(mtx);
            } else if (body) {
                body->setLinearVelocity(sead::Vector3f::zero);
                body->setAngularVelocity(sead::Vector3f::zero);
                body->setTransform(mtx, ksys::phys::PropagateToLinkedMotions(true));
            } else {
                actor->setMtxAndFlag(mtx);
            }
        }
    } else {
        applyAnimDrivenMotion(as_list, actor);
    }

    if (isFinishedAS(getASSlot(), getSequenceBank()))
        setFinished();
}

// The base implementation intentionally does nothing (the original body is an empty function);
// subclasses apply their own animation-driven motion.
void TurnToActorBase::applyAnimDrivenMotion(ksys::as::ASList* as_list, ksys::act::Actor* actor) {}

}  // namespace uking::action
