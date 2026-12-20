#include "Game/Actor/Action/actionHopFlyByTriggers.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringUtil.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

HopFlyByTriggers::HopFlyByTriggers(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HopFlyByTriggers::~HopFlyByTriggers() = default;

bool HopFlyByTriggers::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HopFlyByTriggers::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = getActor()->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mCCAccessor.saveMotionType(cc);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    auto* as_list = getActor()->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    ksys::as::ASEvent event;
    if (!as_list->invokeSequenceCallback(0x44, &event, 0, 0, &ksys::as::getASEventForFirstSlot, 0,
                                         true))
        return;

    f32 speed = 0.0f;
    sead::StringUtil::tryParseF32(&speed, event.mName);
    applyHopVelocity(speed);
}

void HopFlyByTriggers::leave_() {
    mCCAccessor.resetMotionType(getActor()->getCharacterController());
}

void HopFlyByTriggers::loadParams_() {
    getStaticParam(&mXZSpeedMax_s, "XZSpeedMax");
    getStaticParam(&mHopAccRatio_s, "HopAccRatio");
    getStaticParam(&mASName_s, "ASName");
}

void HopFlyByTriggers::calc_() {
    if (auto* as_list = getActor()->getASList()) {
        ksys::as::ASEvent event;
        if (as_list->invokeSequenceCallback(0x44, &event, 0, 0, &ksys::as::getASEventForFirstSlot,
                                            0, true)) {
            f32 speed = 0.0f;
            sead::StringUtil::tryParseF32(&speed, event.mName);
            applyHopVelocity(speed);
        }
    } else {
        setFailed();
    }

    uking::act::reduceAngularVelocityByRatio(getActor(), 0.45f);
    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: codegen only. After normalizing the up direction, our build computes the three
// products with the jump speed before loading the horizontal direction vector, whereas the
// original loads that vector first and interleaves the products; the values, the calls, the
// evaluation order and the function size are identical.
void HopFlyByTriggers::applyHopVelocity(f32 height) {
    auto* actor = getActor();
    auto* cc = actor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    uking::act::ensureInAirState(cc);

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);
    gravity = gravity * 0.0011111111f;

    sead::Vector3f dir = actor->getMtx().getBase(2);
    dir.negate();
    ksys::util::projectOnPlane(&dir, dir, gravity);
    dir.normalize();

    const f32 jump_speed = uking::act::calcJumpSpeedForHeightMaybe(height, &gravity);

    const sead::Vector3f& velocity = actor->getVelocity();
    const f32 xz_speed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    const f32 speed = xz_speed + *mHopAccRatio_s * (*mXZSpeedMax_s - xz_speed);

    sead::Vector3f up_dir = -gravity;
    up_dir.normalize();

    const sead::Vector3f frame_velocity = up_dir * jump_speed + dir * speed;
    uking::act::setCharacterControllerFrameVelocity(cc, frame_velocity);
}

}  // namespace uking::action
