#include "Game/Actor/AI/aiBirdEscape.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

namespace {

/// cos(40 degrees): the largest angle between the opposite of the escape direction and the ground
/// normal's horizontal direction for which the actor still escapes along the ground normal.
constexpr f32 cMaxGroundAngleCos = 0.76604444f;

/// A direction whose components are all within this value counts as degenerate, in which case the
/// actor's forward axis is used instead.
constexpr f32 cDegenerateDirectionEpsilon = 0.1f;

/// The root AI variant that never uses the pre-escape child.
constexpr s32 cRootAiIdxWithoutEscapeBefore = 4;

}  // namespace

BirdEscape::BirdEscape(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BirdEscape::~BirdEscape() = default;

bool BirdEscape::init_(sead::Heap* heap) {
    auto* root_ai = mActor->getRootAi();
    mSkipEscapeBefore =
        (root_ai && root_ai->getI() == cRootAiIdxWithoutEscapeBefore) || *mIsLocatorCreate_m;
    return true;
}

// NON_MATCHING: codegen only. The vectors are allocated differently: our build keeps the
// normalized direction as raw bit patterns (the NaN checks read them as integers) and reloads the
// position from memory instead of keeping it in registers, so the stack slots of the raycast
// arguments are not reused the way the original reuses them and the frame is 0x30 bytes larger.
// The NaN check of the direction's Y component is also done after the merge of the two
// normalization paths instead of inside the branch that computes it, and the negation of the
// direction is folded into the dot product instead of being applied first. Every call, branch and
// computed value is identical.
void BirdEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }

    mCCAccessor.changeMotionType(controller, ksys::act::MotionType::Hover);

    sead::Vector3f pos;
    controller->getCurrentRigidBodyPosition(&pos);

    // Escape directly away from the target position, along the ground plane.
    sead::Vector3f dir = pos - *mTargetPos_d;
    dir.y = 0.0f;
    dir.normalize();

    // The target is (almost) at the actor's position, so escape forward instead.
    if (dir.isNan() ||
        (dir.x <= cDegenerateDirectionEpsilon && dir.x >= -cDegenerateDirectionEpsilon &&
         dir.y <= cDegenerateDirectionEpsilon && dir.y >= -cDegenerateDirectionEpsilon &&
         dir.z <= cDegenerateDirectionEpsilon && dir.z >= -cDegenerateDirectionEpsilon)) {
        dir = mActor->getMtx().getBase(2);
    }

    // Look for the ground the actor is about to escape over. When the slope does not face the
    // escape direction closely enough, escape along the slope instead.
    const sead::Vector3f start = pos - dir * 0.5f;
    const sead::Vector3f end = pos + dir * 7.0f;
    sead::Vector3f hit_normal;
    if (uking::act::raycastEntityGroundAndWaterWithYOffset(start, end, nullptr, &hit_normal,
                                                           nullptr, 1.0f)) {
        hit_normal.y = 0.0f;
        hit_normal.normalize();
        dir.negate();
        if (hit_normal.dot(dir) < cMaxGroundAngleCos)
            dir = hit_normal;
    }

    // Keep the actor alive until the escape has finished.
    mActor->getLodState()->getFlags10().set(0x40);
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);

    const s32 force_end_timer = *mForceEndTimer_s;
    if (force_end_timer < 0)
        mTimer.reset(-1.0f, 0.0f);
    else
        mTimer.reset(static_cast<f32>(force_end_timer));

    if (!*mIsUseEscapeBefore_s || mSkipEscapeBefore) {
        changeChild("逃走", nullptr);
        return;
    }

    // Point the pre-escape child at the position the actor should escape to.
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos + dir * 5.0f, "TargetPos", -1);
    changeChild("逃走前", &pack);
}

// NON_MATCHING: codegen only. CharacterController::getState() returns a wrapper object in the
// original, so the value it yields is spilled to the stack before it is compared; our build keeps
// it in a register and compares it directly, which also lets it set up the frame with one store
// pair instead of an explicit stack adjustment. The calls and the branches are identical.
void BirdEscape::leave_() {
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(mActor));

    // A hovering actor keeps the motion type that enter_() gave it; otherwise the actor falls or
    // walks again, depending on whether it is touching the ground.
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;
    if (controller->getState() == 3)
        return;

    if (controller->isOnGround())
        controller->setMotionType(ksys::act::MotionType::Normal);
    else
        controller->setMotionType(ksys::act::MotionType::InAir);
}

void BirdEscape::calc_() {
    // The timer is only updated while it has not run out; a NaN value counts as running.
    if (!(mTimer.value <= sead::Mathf::epsilon())) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon()) {
            // Clear the death state that keeps the actor from being deleted. The getter is
            // called twice, as in the original.
            if (mActor->getDieInfo())
                mActor->getDieInfo()->mState = 0;
            mActor->deleteEx(ksys::act::Actor::DeleteType::FadeOut,
                             ksys::act::BaseProc::DeleteReason::Normal);
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("逃走前")) {
            changeChild("逃走", nullptr);
        } else if (isCurrentChild("逃走") && *mIsUseEscapeEnd_s) {
            changeChild("逃走終了", nullptr);
        } else {
            setFinished();
        }
        return;
    }

    // The original code also queries the child's changeable state and ignores the result.
    child->isChangeable();
}

bool BirdEscape::isChangeable() const {
    return false;
}

void BirdEscape::loadParams_() {
    getStaticParam(&mForceEndTimer_s, "ForceEndTimer");
    getStaticParam(&mIsUseEscapeBefore_s, "IsUseEscapeBefore");
    getStaticParam(&mIsUseEscapeEnd_s, "IsUseEscapeEnd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getMapUnitParam(&mIsLocatorCreate_m, "IsLocatorCreate");
}

}  // namespace uking::ai
