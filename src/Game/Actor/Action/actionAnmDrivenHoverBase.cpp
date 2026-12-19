#include "Game/Actor/Action/actionAnmDrivenHoverBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

namespace {

/// Scales @a base by the frame delta like VFR::multiply, but keeps the sign of a negative base
/// the same way the original frame-rate-dependent scaling does.
inline f32 frameRateScaledPow(f32 base) {
    if (base >= 0.0f)
        return sead::Mathf::pow(base, ksys::VFR::instance()->getDeltaFrame());

    return -sead::Mathf::pow(-base, ksys::VFR::instance()->getDeltaFrame());
}

}  // namespace

AnmDrivenHoverBase::AnmDrivenHoverBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AnmDrivenHoverBase::~AnmDrivenHoverBase() = default;

bool AnmDrivenHoverBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AnmDrivenHoverBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    if (!mASName_s.isEmpty())
        playAS(mASName_s.cstr(), true, 0, 0, -1.0f);

    if (!mActor->getASList())
        return setFailed();
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();
    mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);
}

void AnmDrivenHoverBase::leave_() {
    mCCAccessor.resetMotionType(mActor->getCharacterController());
}

void AnmDrivenHoverBase::loadParams_() {
    getStaticParam(&mMoveYLimit_s, "MoveYLimit");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mBaseHeight_d, "BaseHeight");
}

// NON_MATCHING: pure codegen. The compiler sinks the sign select into the movement-limit branch
// instead of the entry block, so it re-emits the comparison instead of sharing it; every value,
// call and branch is identical.
void AnmDrivenHoverBase::calc_() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return setFailed();
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return setFailed();

    const sead::Vector3f& move_vec = as_list->getAnimDrivenMoveVec();
    f32 move_y = move_vec.y;

    const f32 height_diff = mActor->getMtx().getTranslation().y - *mBaseHeight_d;
    const f32 sign = height_diff >= 0.0f ? 1.0f : -1.0f;
    if (sead::Mathf::abs(height_diff) > *mMoveYLimit_s && move_y * sign > 0.0f)
        move_y *= 0.8f;
    else if (move_y < 0.0f && mActor->getInWater())
        move_y *= 0.6f;

    sead::Vector3f velocity = mActor->getVelocity();
    velocity.y = move_y;
    velocity.x *= frameRateScaledPow(*mPosReduceRatio_s);
    velocity.z *= frameRateScaledPow(*mPosReduceRatio_s);
    uking::act::setCharacterControllerFrameVelocity(cc, velocity);
}

}  // namespace uking::action
