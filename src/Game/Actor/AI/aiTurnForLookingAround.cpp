#include "Game/Actor/AI/aiTurnForLookingAround.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

TurnForLookingAround::TurnForLookingAround(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TurnForLookingAround::~TurnForLookingAround() = default;

bool TurnForLookingAround::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TurnForLookingAround::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = State::Init;

    const sead::Matrix34f& mtx = getActor()->getMtx();
    mDir.x = mtx(0, 2);
    mDir.y = mtx(1, 2);
    mDir.z = mtx(2, 2);
    mDir.normalize();

    changeToTurnChildAtRotatedPos();
}

// NON_MATCHING: pure codegen difference. The normalized direction is kept in different registers
// across the helper call and the arithmetic operands are ordered differently; the values and result
// are identical.
void TurnForLookingAround::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回転")) {
            if (mState == State::TurnedToForwardPosAgain)
                setFinished();
            else
                changeChild("待機", nullptr);
            return;
        }

        if (!isCurrentChild("待機"))
            return;

        if (mState == State::TurnedToRotatedPos) {
            if (sead::Mathf::roundAngle(*mAngle_s) > sead::Mathf::pi() / 2)
                changeToTurnChildAtForwardPos();
            else
                changeToTurnChildAtNegatedRotatedPos();
        } else if (mState == State::TurnedToForwardPos) {
            changeToTurnChildAtNegatedRotatedPos();
        } else if (mState == State::TurnedToNegatedRotatedPos) {
            changeToTurnChildAtForwardPosAgain();
        } else {
            setFinished();
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (mState != State::TurnedToForwardPos)
        return;

    const sead::Matrix34f& mtx = getActor()->getMtx();
    sead::Vector3f dir;
    dir.x = mtx(0, 2);
    dir.y = mtx(1, 2);
    dir.z = mtx(2, 2);
    dir.normalize();

    sead::Vector3f offset = mDir;
    sead::rotateY(&offset, -*mAngle_s);

    // If the actor has already turned past the target direction, advance to the next phase.
    if (dir.z * offset.x - dir.x * offset.z < 0.0f)
        changeToTurnChildAtNegatedRotatedPos();
}

// NON_MATCHING: pure codegen difference. The compiler assigns the local vectors different stack
// space and schedules the component loads and additions in a different order; the values and result
// are identical.
void TurnForLookingAround::changeToTurnChildAtRotatedPos() {
    sead::Vector3f offset = mDir;
    if (*mAngle_s != 0.0f)
        sead::rotateY(&offset, *mAngle_s);

    sead::Vector3f pos = getActor()->getMtx().getTranslation() + offset;

    {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("回転", &pack);
    }
    mState = State::TurnedToRotatedPos;
}

// NON_MATCHING: pure codegen difference. The compiler assigns the local vectors different stack
// space and schedules the component loads and additions in a different order; the values and result
// are identical.
void TurnForLookingAround::changeToTurnChildAtForwardPos() {
    sead::Vector3f pos = getActor()->getMtx().getTranslation() + mDir;

    {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("回転", &pack);
    }
    mState = State::TurnedToForwardPos;
}

// NON_MATCHING: pure codegen difference. The compiler assigns the local vectors different stack
// space and schedules the component loads and additions in a different order; the values and result
// are identical.
void TurnForLookingAround::changeToTurnChildAtNegatedRotatedPos() {
    sead::Vector3f offset = mDir;
    if (*mAngle_s != 0.0f)
        sead::rotateY(&offset, -*mAngle_s);

    sead::Vector3f pos = getActor()->getMtx().getTranslation() + offset;

    {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("回転", &pack);
    }
    mState = State::TurnedToNegatedRotatedPos;
}

// NON_MATCHING: pure codegen difference. The compiler assigns the local vectors different stack
// space and schedules the component loads and additions in a different order; the values and result
// are identical.
void TurnForLookingAround::changeToTurnChildAtForwardPosAgain() {
    sead::Vector3f pos = getActor()->getMtx().getTranslation() + mDir;

    {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("回転", &pack);
    }
    mState = State::TurnedToForwardPosAgain;
}

void TurnForLookingAround::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TurnForLookingAround::loadParams_() {
    getStaticParam(&mAngle_s, "Angle");
}

}  // namespace uking::ai
