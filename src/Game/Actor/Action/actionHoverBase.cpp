#include "Game/Actor/Action/actionHoverBase.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

HoverBase::HoverBase(const InitArg& arg) : FreeMovingAction(arg) {}

bool HoverBase::init_(sead::Heap* heap) {
    return FreeMovingAction::init_(heap);
}

void HoverBase::enter_(ksys::act::ai::InlineParamPack* params) {
    FreeMovingAction::enter_(params);
    mFlags.set(Flag::Changeable);
}

void HoverBase::leave_() {
    FreeMovingAction::leave_();
}

void HoverBase::loadParams_() {
    FreeMovingAction::loadParams_();
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
}

void HoverBase::calc_() {
    if (auto* cc = mActor->getCharacterController()) {
        uking::act::dampCharacterControllerLinearVelocity(cc, *mPosReduceRatio_s);
        uking::act::dampCharacterControllerAngularVelocity(cc, *mAngReduceRatio_s);
    } else if (auto* body = mActor->getMainBody()) {
        uking::act::dampRigidBodyLinearVelocity(body, *mPosReduceRatio_s);
        uking::act::dampRigidBodyAngularVelocity(body, *mAngReduceRatio_s);
    }
}

}  // namespace uking::action
