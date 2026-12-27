#include "Game/Actor/AI/aiFishRoot.h"
#include <gsys/gsysModel.h>
#include <prim/seadBitUtil.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectFish.h"

namespace uking::ai {

FishRoot::FishRoot(const InitArg& arg) : CapturedActorRoot(arg) {}

FishRoot::~FishRoot() = default;

bool FishRoot::init_(sead::Heap* heap) {
    return CapturedActorRoot::init_(heap);
}

void FishRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    CapturedActorRoot::enter_(params);
}

void FishRoot::leave_() {
    CapturedActorRoot::leave_();
}

void FishRoot::loadParams_() {
    CapturedActorRoot::loadParams_();
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOnGroundDepth_s, "OnGroundDepth");
    getStaticParam(&mNextJumpTimeBase_s, "NextJumpTimeBase");
    getStaticParam(&mNextJumpTimeRand_s, "NextJumpTimeRand");
    getStaticParam(&mAllowReturnThreatDist_s, "AllowReturnThreatDist");
    getStaticParam(&mFrameUntilOutOfWater_s, "FrameUntilOutOfWater");
    getStaticParam(&mDistRunFromPlayerOnReturn_s, "DistRunFromPlayerOnReturn");
    getStaticParam(&mIgnoreFoodBase_s, "IgnoreFoodBase");
    getStaticParam(&mIgnoreFoodRand_s, "IgnoreFoodRand");
    getStaticParam(&mIgnoreFoodAfterSuccessBase_s, "IgnoreFoodAfterSuccessBase");
    getStaticParam(&mIgnoreFoodAfterSuccessRand_s, "IgnoreFoodAfterSuccessRand");
}

// NON_MATCHING: The BoneAccessKey overload of search stays out of line here. The original
// inlines its lookup of the model unit and bone name before calling the name overload.
void FishRoot::BoneNode::init(const ksys::res::GParamListObjectFish* params, gsys::Model* model,
                              const sead::SafeString& name, s32 index) {
    if (!model)
        return;

    if (name.isEmpty()) {
        key.getKey().reset();
    } else {
        // The chain is counted by looking up each spine and tail bone before creating its nodes.
        const auto bone = sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(name));
        key.search(model, bone);
    }
    bone_name = name;
    restore_speed_rate =
        params->mRestoreSpeedRate.ref() + index * params->mRestoreSpeedRateAdd.ref();
    limit_angle = params->mLimitAngle.ref() + index * params->mLimitAngleAdd.ref();
}

bool FishRoot::shouldFlee() {
    return CapturedActorRoot::shouldFlee();
}

bool FishRoot::shouldChangeToDeath() {
    if (CapturedActorRoot::shouldChangeToDeath())
        return true;
    const auto* actor = mActor;
    if (const auto* object = actor->getChemicalObject(0)) {
        if (object->getElementLevel() > 0.0f)
            return true;
    }

    auto* cc = mActor->getCharacterController();
    if (cc && mActor->getInWater()) {
        if (cc->mFlags1.isOnBit(4) && !cc->isWaterClimbEnabled())
            return true;
    }
    return false;
}

bool FishRoot::shouldDeleteAfterFlee() {
    return false;
}

void FishRoot::changeToDeath() {
    if (auto* cc = mActor->getCharacterController())
        cc->setContactNone();
    CapturedActorRoot::changeToDeath();
}

}  // namespace uking::ai
