#include "Game/Actor/AI/aiMiniGolemRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

namespace {
// XLink property that holds the ratio the golem's lift death fade is at.
constexpr u32 cXLinkPropertyLiftDeadFade = 0x1d;
}  // namespace

MiniGolemRoot::MiniGolemRoot(const InitArg& arg) : GolemRootBase(arg) {}

MiniGolemRoot::~MiniGolemRoot() = default;

bool MiniGolemRoot::init_(sead::Heap* heap) {
    return GolemRootBase::init_(heap);
}

void MiniGolemRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsHeldUpsideDown = false;
    mLiftTimer.reset(0.0f, 1.0f);
    GolemRootBase::enter_(params);
}

void MiniGolemRoot::calc_() {
    if (mIsHeldUpsideDown) {
        mLiftTimer.update();

        if (mLiftTimer.value >= static_cast<f32>(*mLiftDeadTime_s)) {
            if (auto* life = mActor->getLife())
                *life = 0;
        }

        if (auto* as_list = mActor->getASList()) {
            const f32 dead_time = static_cast<f32>(*mLiftDeadTime_s);
            const f32 ratio =
                sead::Mathf::clamp((dead_time - mLiftTimer.value) / dead_time, 0.0f, 1.0f);
            as_list->setModelEffectAmountAll(ratio);
            mActor->setXLinkPropertyValue(cXLinkPropertyLiftDeadFade, ratio, false);
        }
    }

    GolemRootBase::calc_();
    updateGrab(false);
}

void MiniGolemRoot::leave_() {
    GolemRootBase::leave_();
}

void MiniGolemRoot::loadParams_() {
    GolemRootBase::loadParams_();
    getStaticParam(&mLiftDeadTime_s, "LiftDeadTime");
    getAITreeVariable(&mIsAllowReactionLift_a, "IsAllowReactionLift");
}

void MiniGolemRoot::changeToReaction() {
    if (mIsHeldUpsideDown)
        changeChild("逆さまリアクション", nullptr);
    else
        GolemRootBase::changeToReaction();
}

void MiniGolemRoot::changeToNormal() {
    if (mIsHeldUpsideDown)
        changeChild("逆さま", nullptr);
    else
        GolemRootBase::changeToNormal();
}

void MiniGolemRoot::changeToHeld() {
    // The original also queries the character controller and discards the result.
    mActor->getCharacterController();
    mIsHeldUpsideDown = true;
    EnemyRoot::changeToHeld();
}

bool MiniGolemRoot::isAttentionReceivableMaybe() {
    if (isCurrentChild("所持"))
        return false;

    if (isReacting())
        return *mIsAllowReactionLift_a;

    return true;
}

bool MiniGolemRoot::isReacting() {
    return isCurrentChild("リアクション") || isCurrentChild("逆さまリアクション");
}

}  // namespace uking::ai
