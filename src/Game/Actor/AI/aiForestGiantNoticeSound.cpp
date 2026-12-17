#include "Game/Actor/AI/aiForestGiantNoticeSound.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

ForestGiantNoticeSound::ForestGiantNoticeSound(const InitArg& arg) : EnemyNoticeSound(arg) {}

// NON_MATCHING: pure codegen difference. The compiler emits a tail call to the base class's
// empty destructor instead of inlining it and tail-calling the Ai destructor directly.
ForestGiantNoticeSound::~ForestGiantNoticeSound() = default;

bool ForestGiantNoticeSound::init_(sead::Heap* heap) {
    return EnemyNoticeSound::init_(heap);
}

void ForestGiantNoticeSound::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeSound::enter_(params);
}

void ForestGiantNoticeSound::calc_() {
    EnemyNoticeSound::calc_();
}

void ForestGiantNoticeSound::leave_() {
    EnemyNoticeSound::leave_();
}

void ForestGiantNoticeSound::changeToNotice() {
    sead::Vector3f front_dir;
    uking::action::getActorFrontOnGravityPlane(&front_dir, getActor());

    sead::Vector3f dir = *mTargetPos_d - getActor()->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();

    if (front_dir.dot(dir) >= sead::Mathf::cos(*mFrontAngle_s))
        changeToActionChild();
    else
        changeToNoticeChildMaybe();
}

void ForestGiantNoticeSound::updateLookAt() {
    if (*mUseSimpleOffset_s)
        setBoneControlLookAtPosWithOffset(getActor(), *mTargetPos_d);
    else
        setBoneControlLookAtPos(getActor(), *mTargetPos_d);
}

void ForestGiantNoticeSound::loadParams_() {
    EnemyNoticeSound::loadParams_();
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mUseSimpleOffset_s, "UseSimpleOffset");
}

}  // namespace uking::ai
