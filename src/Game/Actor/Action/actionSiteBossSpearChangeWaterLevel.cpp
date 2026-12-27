#include "Game/Actor/Action/actionSiteBossSpearChangeWaterLevel.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

SiteBossSpearChangeWaterLevel::SiteBossSpearChangeWaterLevel(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SiteBossSpearChangeWaterLevel::~SiteBossSpearChangeWaterLevel() = default;

bool SiteBossSpearChangeWaterLevel::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossSpearChangeWaterLevel::enter_(ksys::act::ai::InlineParamPack*) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mActor->getMtx().getTranslation(mTargetPos);
    mMoveTimer.reset(240.0f);
    if (auto* controller = mActor->getCharacterController())
        controller->setAngularVelocity(sead::Vector3f::zero);
    mAnimationFinished = false;
}

void SiteBossSpearChangeWaterLevel::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setVelocity(sead::Vector3f::zero);
}

void SiteBossSpearChangeWaterLevel::loadParams_() {
    getStaticParam(&mIsSignalOn_s, "IsSignalOn");
    getStaticParam(&mASName_s, "ASName");
}

void SiteBossSpearChangeWaterLevel::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
