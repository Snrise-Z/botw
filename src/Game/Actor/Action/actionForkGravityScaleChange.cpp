#include "Game/Actor/Action/actionForkGravityScaleChange.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

ForkGravityScaleChange::ForkGravityScaleChange(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkGravityScaleChange::~ForkGravityScaleChange() = default;

bool ForkGravityScaleChange::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkGravityScaleChange::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* cc = mActor->getCharacterController()) {
        mSavedGravityFactor = cc->mGravityFactor;
        cc->setGravityFactor(*mScale_s);
    } else if (auto* body = mActor->getMainBody()) {
        mSavedGravityFactor = body->getGravityFactor();
        body->setGravityFactor(*mScale_s);
    }
    mFlags.set(Flag::Changeable);
}

void ForkGravityScaleChange::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setGravityFactor(mSavedGravityFactor);
    else if (auto* body = mActor->getMainBody())
        body->setGravityFactor(mSavedGravityFactor);
}

void ForkGravityScaleChange::loadParams_() {
    getStaticParam(&mScale_s, "Scale");
}

void ForkGravityScaleChange::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
