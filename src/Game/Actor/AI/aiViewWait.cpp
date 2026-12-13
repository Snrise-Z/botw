#include "Game/Actor/AI/aiViewWait.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

ViewWait::ViewWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ViewWait::~ViewWait() = default;

void ViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isFacingTarget())
        changeToWait();
    else
        changeToTurn();
}

bool ViewWait::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("待機"))
        return false;
    return getCurrentChild()->isFinished();
}

bool ViewWait::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

sead::Vector3f* ViewWait::getTargetPos() {
    return mTargetPos_d;
}

bool ViewWait::handleStateTransition() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("待機")) {
            setFinished();
        } else if (isCurrentChild("回転")) {
            changeToWait();
            return true;
        }
    }
    return false;
}

void ViewWait::changeToWait() {
    mIsWaitingToTurn = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getTargetPos(), "TargetPos", -1);
    addChildParams(&pack);
    changeChild("待機", &pack);
}

void ViewWait::changeToTurn() {
    mIsWaitingToTurn = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getTargetPos(), "TargetPos", -1);
    addChildParams(&pack);
    changeChild("回転", &pack);
}

// NON_MATCHING: pure codegen difference. The forward direction is kept live across the character
// controller lookup in general-purpose registers instead of floating-point ones, some vector
// loads/stores are paired, and equivalent branch conditions are chosen; the values and result are
// identical.
bool ViewWait::isFacingTarget() {
    sead::Vector3f front_dir(mActor->getMtx()(0, 2), 0.0f, mActor->getMtx()(2, 2));
    front_dir.normalize();

    sead::Vector3f up_dir;
    if (auto* cc = mActor->getCharacterController()) {
        up_dir = -cc->mGravity;
        if (up_dir.normalize() < sead::Mathf::epsilon())
            up_dir = sead::Vector3f::ey;
    } else {
        up_dir = sead::Vector3f::ey;
    }

    sead::Vector3f dir = *getTargetPos() - mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up_dir);
    dir.y = 0.0f;
    const f32 len = dir.normalize();

    if (len > sead::Mathf::epsilon() || len < -sead::Mathf::epsilon())
        return front_dir.dot(dir) >= sead::Mathf::cos(*mTurnStartAngle_s);
    return true;
}

void ViewWait::addChildParams(ksys::act::ai::InlineParamPack* params) {}

// NON_MATCHING: pure codegen difference. The compiler stores the two equal timer values with two
// separate stores instead of a paired store; the stored values are identical.
void ViewWait::calc_() {
    mTimer.update();

    if (handleStateTransition())
        return;

    auto* child = getCurrentChild();

    if (!*mCheckOnce_s && isCurrentChild("待機")) {
        if (isFacingTarget()) {
            mIsWaitingToTurn = false;
        } else if (mIsWaitingToTurn) {
            mTimer.update();
        } else {
            mIsWaitingToTurn = true;
            const s32 wait_time = sead::GlobalRandom::instance()->getU32(3) + 4;
            mTimer.reset(wait_time);
        }

        if (child->isChangeable() && mIsWaitingToTurn && mTimer.value <= sead::Mathf::epsilon()) {
            changeToTurn();
            return;
        }
    }

    child->setDynamicParam(*getTargetPos(), "TargetPos");
}

void ViewWait::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
