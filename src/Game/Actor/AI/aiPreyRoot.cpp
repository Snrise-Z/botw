#include "Game/Actor/AI/aiPreyRoot.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PreyRoot::PreyRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PreyRoot::~PreyRoot() = default;

bool PreyRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PreyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void PreyRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PreyRoot::loadParams_() {
    getStaticParam(&mAfterEscapeForceEndState_s, "AfterEscapeForceEndState");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mEscapeForceEndTime_s, "EscapeForceEndTime");
    getStaticParam(&mIsCheckFreeFall_s, "IsCheckFreeFall");
    getStaticParam(&mIsCheckStuckConsiderY_s, "IsCheckStuckConsiderY");
    getStaticParam(&mIsUseWeakForcePushOutside_s, "IsUseWeakForcePushOutside");
    getStaticParam(&mIsEnableEscapeForceEndCheck_s, "IsEnableEscapeForceEndCheck");
    getAITreeVariable(&mCreateDeadConditionType_a, "CreateDeadConditionType");
    getAITreeVariable(&mFramesStuckOnTerrain_a, "FramesStuckOnTerrain");
    getAITreeVariable(&mIsStuckOnTerrain_a, "IsStuckOnTerrain");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool PreyRoot::isInDeepWater() const {
    if (!mActor->getInWater().load())
        return false;
    const f32 y = mActor->getMtx().getTranslation().y;
    return mActor->getWaterSurfaceY() - y > *mInWaterDepth_s;
}

bool PreyRoot::shouldChangeToInWaterAction() {
    return isInDeepWater() && !isCurrentChild("水中行動");
}

// NON_MATCHING: The masked ride state stays in a register rather than spilling to the stack.
bool PreyRoot::shouldChangeToRiding() {
    return mActor->getRideable() &&
           (mActor->getRideable()->getProcLink().mRideState.load() & 0xff) &&
           !isCurrentChild("騎乗中");
}

// NON_MATCHING: The compiler normalizes the stored falling bool again before returning it.
bool PreyRoot::shouldChangeToFall() {
    if (!*mIsChangeableStateFreeFall_a || isCurrentChild("落下"))
        return false;
    return mIsFalling;
}

bool PreyRoot::isFallStateEndedMaybe() {
    if (isCurrentChild("落下") && !mIsFalling)
        return true;
    return false;
}

// NON_MATCHING: The two controller flags are tested separately instead of a combined mask.
bool PreyRoot::isInWaterMaybe() const {
    if (!isInDeepWater())
        return false;
    const auto* controller = mActor->getCharacterController();
    if (controller) {
        if (controller->isWaterClimbEnabled() && controller->mState == 1)
            return true;
        if (controller->mFlags1.isOnBit(4) && !controller->isWaterClimbEnabled())
            return true;
    }
    return false;
}

void PreyRoot::updateGrabAttClient() {
    auto* actor = mActor;
    auto* held_state = actor->getHeldState();
    if (held_state && !isCurrentChild("所持") && !act::isActorSpeedAboveOne(held_state))
        ksys::act::enableAttClient(actor, "Grab");
    else
        ksys::act::disableAttClient(actor, "Grab");
}

void PreyRoot::changeToNormalOnStateEnd() {
    if (isCurrentChild("水中行動") && !isInDeepWater())
        PreyRoot::changeToNormalAction();
    else if (isFallStateEndedMaybe())
        PreyRoot::changeToNormalAction();
}

void PreyRoot::changeToNormalAction() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("通常行動", &params);
}

void PreyRoot::changeToInitialState() {
    const auto* life = mActor->getLife();
    if (life && *life <= 0)
        changeToReaction();
    else
        PreyRoot::changeToNormalAction();
}

void PreyRoot::changeToFall() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("落下", &params);
}

void PreyRoot::fadeoutDelete() {
    if (auto* die_info = mActor->getDieInfo())
        die_info->mState = 0;
    mActor->deleteEx(ksys::act::Actor::DeleteType::FadeOut,
                     ksys::act::BaseProc::DeleteReason::Normal);
}

}  // namespace uking::ai
