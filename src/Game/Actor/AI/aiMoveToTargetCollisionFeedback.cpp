#include "Game/Actor/AI/aiMoveToTargetCollisionFeedback.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

MoveToTargetCollisionFeedback::MoveToTargetCollisionFeedback(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

MoveToTargetCollisionFeedback::~MoveToTargetCollisionFeedback() = default;

bool MoveToTargetCollisionFeedback::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MoveToTargetCollisionFeedback::enter_(ksys::act::ai::InlineParamPack* params) {
    mOriginalTargetPos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mOriginalTargetPos, "TargetPos", -1);
    changeChild("移動", &pack);
    mDistanceScale = 1.0f;
}

void MoveToTargetCollisionFeedback::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MoveToTargetCollisionFeedback::loadParams_() {
    getStaticParam(&mCooldownFramesTargetAdjust_s, "CooldownFramesTargetAdjust");
    getStaticParam(&mFramesUntilRetryOriginalPos_s, "FramesUntilRetryOriginalPos");
    getStaticParam(&mIdealDepthMin_s, "IdealDepthMin");
    getStaticParam(&mIdealDepthMax_s, "IdealDepthMax");
    getStaticParam(&mIgnoreYComponentThreshold_s, "IgnoreYComponentThreshold");
    getStaticParam(&mUseMoveAwayFromPos_s, "UseMoveAwayFromPos");
    getStaticParam(&mRetryOriginalPos_s, "RetryOriginalPos");
    getStaticParam(&mIsAdjustDepthOnCollision_s, "IsAdjustDepthOnCollision");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveAwayFromPos_d, "MoveAwayFromPos");
}

// NON_MATCHING: the two depth corrections share the absolute difference and addition, and the
// horizontal components of the position and directions use different registers.
void MoveToTargetCollisionFeedback::calc_() {
    if (isFinished() || isFailed())
        return;
    auto* child = getCurrentChild();
    if (!child)
        return;
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            return setFinished();
        return setFailed();
    }

    if (*mRetryOriginalPos_s) {
        mRetryTimer.update();
        if (mRetryTimer.value <= sead::Mathf::epsilon()) {
            mRetryTimer.reset(1.0f, 0.0f);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mOriginalTargetPos, "TargetPos", -1);
            changeChild("移動", &pack);
        }
    }

    mAdjustCooldown.update();
    if (!(mAdjustCooldown.value <= sead::Mathf::epsilon()))
        return;
    auto* actor = mActor;
    if (!act::hasSteepContact(actor, false) && !act::isBgGroundHit(actor, false))
        return;

    mAdjustCooldown.value = mAdjustCooldown.previous_value = *mCooldownFramesTargetAdjust_s;
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();
    cc->setSpeed(0.0f);

    sead::Vector3f dir{0.0f, 0.0f, 0.0f};
    const s32 count = act::getNumOnGroundContactsForActor(mActor);
    for (s32 i = 0; i < count; ++i) {
        const auto* contact = act::getOnGroundContactForActor(mActor, i);
        if (!contact || contact->separatingNormal.y >= *mIgnoreYComponentThreshold_s)
            continue;
        dir.x += contact->separatingNormal.x;
        dir.z += contact->separatingNormal.z;
    }
    if (dir.x == 0.0f && dir.z == 0.0f)
        return;
    dir.normalize();

    const auto pos = mActor->getMtx().getTranslation();
    if (*mUseMoveAwayFromPos_s) {
        auto toward_source = *mMoveAwayFromPos_d - pos;
        toward_source.y = 0.0f;
        toward_source.normalize();
        if (dir.dot(toward_source) > 0.0f)
            dir -= toward_source * 0.25f;
        else
            mDistanceScale = 0.1f;
    } else {
        auto toward_target = mOriginalTargetPos - pos;
        toward_target.normalize();
        if (dir.dot(toward_target) > 0.0f)
            dir += toward_target * 0.75f;
    }
    dir.normalize();

    const auto delta = pos - mOriginalTargetPos;
    const f32 distance = sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z) * mDistanceScale;
    mDistanceScale -= 0.25f;
    if (mDistanceScale <= 0.0f)
        return setFailed();

    auto target = pos + dir * distance;
    if (*mIsAdjustDepthOnCollision_s) {
        const f32 depth = mActor->getDepthInWater();
        if (depth < *mIdealDepthMin_s)
            target.y += -0.5f * sead::Mathf::abs(*mIdealDepthMin_s - depth);
        else if (depth > *mIdealDepthMax_s)
            target.y += 0.5f * sead::Mathf::abs(*mIdealDepthMax_s - depth);
    }

    child->setFinished();
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("移動", &pack);
    if (*mRetryOriginalPos_s)
        mRetryTimer.reset(*mFramesUntilRetryOriginalPos_s);
}

}  // namespace uking::ai
