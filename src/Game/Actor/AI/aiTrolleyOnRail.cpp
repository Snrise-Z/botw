#include "Game/Actor/AI/aiTrolleyOnRail.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Reaction/actContactReactionUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/VFR.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2HandleSLink.h"
#include "xlink2/xlink2UserInstance.h"
#include "xlink2/xlink2Util.h"

namespace uking::ai {

namespace {

bool isHandleValid(xlink2::HandleSLink* handle) {
    xlink2::Event* event = handle->getEvent();
    return event != nullptr && event->getCreateId() == static_cast<u32>(handle->getCreateId());
}

/// Fades or kills the event held by `handle`, mirroring xlink2::HandleSLink::fade.
void fadeHandle(xlink2::HandleSLink* handle, s32 time) {
    xlink2::Event* event = handle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(handle->getCreateId()))
        return;

    xlink2::UserInstance* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));

    user->printLogFadeOrKill(
        handle->getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle->getEvent()->getAssetCallTable()->keyNamePos));

    handle->getEvent()->fade(time);
}

}  // namespace

// Velocity blending tuning for calc_(). The blending factors are interpolated towards 1.0 (that
// is, keep the current velocity) while the distance from the rail goes from the minimum to the
// maximum. Their order matches how the original binary lays them out in memory.
[[gnu::visibility("hidden")]] f32 sBlendParams[] = {
    0.2f,   // minimum distance from the rail
    1.0f,   // maximum distance from the rail
    0.1f,   // linear velocity, rail X axis
    1.0f,   // linear velocity, rail Y axis
    1.0f,   // linear velocity, rail Z axis
    0.95f,  // angular velocity, rail X axis
    0.1f,   // angular velocity, rail Y axis
    0.85f,  // angular velocity, rail Z axis
};

TrolleyOnRail::TrolleyOnRail(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TrolleyOnRail::~TrolleyOnRail() = default;

bool TrolleyOnRail::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TrolleyOnRail::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = mActor->getMainBody()) {
        body->setGravityFactor(1.0f);
        body->setContactLayerAndGroundHitAndHandler(
            body->getContactLayer(), ksys::phys::GroundHit::MovingTrolley,
            uking::act::getActorPhysicsSystemGroupHandler(mActor,
                                                          ksys::phys::ContactLayerType::Entity));
    }

    mFlags.set(Flag::Changeable);
    mLastSpeed = 0.0f;
    mBreakSoundCooldown = 0;
}

void TrolleyOnRail::leave_() {
    fadeHandle(&mRollSound, -1);

    if (auto* body = mActor->getMainBody()) {
        body->setGravityFactor(1.0f);
        body->setContactLayerAndGroundHitAndHandler(
            body->getContactLayer(), ksys::phys::GroundHit::HitAll,
            uking::act::getActorPhysicsSystemGroupHandler(mActor,
                                                          ksys::phys::ContactLayerType::Entity));
    }
}

void TrolleyOnRail::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mVelocityReduce_d, "VelocityReduce");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

// NON_MATCHING: codegen only. All operations, their order and the values are identical, but the
// compiler allocates registers and schedules the floating point math differently (so the final
// register copies differ).
void TrolleyOnRail::calc_() {
    if (auto* reaction_unit = mActor->getContactReactionUnit())
        reaction_unit->setOnRail(true);

    const f32 rail_dist = *mRailDist_d;
    if (rail_dist < 0.0f)
        return;

    const sead::Vector3f rail_pos = *mRailPos_d;
    sead::Vector3f rail_dir = *mRailDir_d;

    // Normalized distance from the rail, used to interpolate the velocity blending factors.
    const f32 dist_ratio = sead::Mathf::clamp(
        (rail_dist - sBlendParams[0]) / (sBlendParams[1] - sBlendParams[0]), 0.0f, 1.0f);

    auto* body = mActor->getMainBody();
    if (body == nullptr)
        return;

    const sead::Matrix34f& actor_mtx = mActor->getMtx();
    const sead::Vector3f actor_z(actor_mtx.m[0][2], actor_mtx.m[1][2], actor_mtx.m[2][2]);

    // Orient the rail direction along the trolley's current facing.
    if (rail_dir.dot(actor_z) < 0.0f)
        rail_dir.negate();

    sead::Vector3f axis_x = sead::Vector3f::ey.cross(rail_dir);
    axis_x.normalize();
    const sead::Vector3f axis_y = rail_dir.cross(axis_x);

    sead::Matrix34f target_mtx;
    target_mtx.setBase(0, axis_x);
    target_mtx.setBase(1, axis_y);
    target_mtx.setBase(2, rail_dir);
    target_mtx.setTranslation(rail_pos);

    sead::Vector3f linear_vel;
    body->getLinearVelocity(&linear_vel);
    sead::Vector3f angular_vel;
    body->getAngularVelocity(&angular_vel);
    sead::Vector3f target_linear_vel;
    sead::Vector3f target_angular_vel;
    body->computeVelocities(&target_linear_vel, &target_angular_vel, target_mtx);

    // The original reads the frame delta here and discards it.
    ksys::VFR::instance()->getDeltaFrame();

    // Blend the velocities that are needed to reach the rail pose with the current ones, per
    // axis of the rail pose.
    const f32 linear_keep_x = sead::lerp(sBlendParams[2], 1.0f, dist_ratio);
    const f32 linear_keep_y = sead::lerp(sBlendParams[3], 1.0f, dist_ratio);
    const f32 linear_keep_z = sead::lerp(sBlendParams[4], 1.0f, dist_ratio);
    const f32 angular_keep_x = sead::lerp(sBlendParams[5], 1.0f, dist_ratio);
    const f32 angular_keep_y = sead::lerp(sBlendParams[6], 1.0f, dist_ratio);
    const f32 angular_keep_z = sead::lerp(sBlendParams[7], 1.0f, dist_ratio);

    f32 linear_x = target_linear_vel.dot(axis_x);
    f32 linear_y = target_linear_vel.dot(axis_y);
    f32 linear_z = target_linear_vel.dot(rail_dir);
    linear_x += linear_keep_x * (linear_vel.dot(axis_x) - linear_x);
    linear_y += linear_keep_y * (linear_vel.dot(axis_y) - linear_y);
    linear_z += linear_keep_z * (linear_vel.dot(rail_dir) - linear_z);

    // The velocity along the rail is reduced while the rail is nearly vertical.
    const f32 rail_scale = 1.0f - (1.0f - sead::Mathf::abs(rail_dir.y)) * *mVelocityReduce_d;
    body->setLinearVelocity(axis_x * linear_x + axis_y * linear_y +
                            rail_dir * linear_z * rail_scale);

    f32 angular_x = target_angular_vel.dot(axis_x);
    f32 angular_y = target_angular_vel.dot(axis_y);
    f32 angular_z = target_angular_vel.dot(rail_dir);
    angular_x += angular_keep_x * (angular_vel.dot(axis_x) - angular_x);
    angular_y += angular_keep_y * (angular_vel.dot(axis_y) - angular_y);
    angular_z += angular_keep_z * (angular_vel.dot(rail_dir) - angular_z);
    body->setAngularVelocity(axis_x * angular_x + axis_y * angular_y + rail_dir * angular_z);

    // Reduce gravity while the trolley is moving along the rail's forward direction.
    const f32 gravity_dir = linear_vel.dot(rail_dir) > 0.0f ? -1.0f : 1.0f;
    body->setGravityFactor(sead::Mathf::clamp(rail_dir.y * gravity_dir + 0.5f, 0.0f, 1.0f));

    const f32 speed = mActor->getVelocity().length();
    if (speed > 0.005f && !isHandleValid(&mRollSound))
        mRollSound = ksys::snd::searchAndEmitSLink(mActor, "RunOnRail", false);

    // Play a sound when the trolley suddenly slows down, with a short cooldown.
    if (mLastSpeed - speed >= 0.1f && mBreakSoundCooldown < 1) {
        ksys::snd::searchAndEmitSLink(mActor, "BreakOnRail", false);
        mBreakSoundCooldown = 5;
    }
    mLastSpeed = speed;
    if (mBreakSoundCooldown > 0)
        --mBreakSoundCooldown;
}

}  // namespace uking::ai
