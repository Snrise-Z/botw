#include "Game/Actor/AI/aiTrolleyGrabbedByMagnet.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/MagneComponent.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

TrolleyGrabbedByMagnet::TrolleyGrabbedByMagnet(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TrolleyGrabbedByMagnet::~TrolleyGrabbedByMagnet() = default;

bool TrolleyGrabbedByMagnet::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TrolleyGrabbedByMagnet::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = mActor->getMainBody())
        body->setFrictionScale(0.0f);
    mFlags.set(Flag::Changeable);
}

void TrolleyGrabbedByMagnet::leave_() {
    if (auto* body = mActor->getMainBody())
        body->setFrictionScale(1.0f);
}

// NON_MATCHING: the sign test used to compute the target angular velocity's magnitude reuses
// the comparison from the normalization instead of recomputing it, and the blend of the current
// and target angular velocities is scheduled in a different order; codegen only.
void TrolleyGrabbedByMagnet::calc_() {
    const f32 rail_dist = *mRailDist_d;
    const sead::Vector3f rail_pos = *mRailPos_d;
    sead::Vector3f rail_dir = *mRailDir_d;

    auto* magne = mActor->getMagneComponent();
    if (magne != nullptr && magne->isMagneGrabbed()) {
        if (!(rail_dist < 0.0f)) {
            const sead::Matrix34f& actor_mtx = mActor->getMtx();
            const sead::Vector3f actor_pos(actor_mtx.m[0][3], actor_mtx.m[1][3], actor_mtx.m[2][3]);
            const sead::Vector3f actor_z(actor_mtx.m[0][2], actor_mtx.m[1][2], actor_mtx.m[2][2]);

            // Orient the rail direction along the trolley's current facing.
            if (rail_dir.dot(actor_z) < 0.0f)
                rail_dir.negate();

            sead::Vector3f axis_x = sead::Vector3f::ey.cross(rail_dir);
            axis_x.normalize();
            sead::Vector3f axis_y = rail_dir.cross(axis_x);

            sead::Matrix34f target_mtx;
            target_mtx.setBase(0, axis_x);
            target_mtx.setBase(1, axis_y);
            target_mtx.setBase(2, rail_dir);
            target_mtx.setTranslation(rail_pos);

            ksys::phys::RigidBody* body = mActor->getMainBody();
            if (body != nullptr) {
                sead::Vector3f linear_vel;
                body->getLinearVelocity(&linear_vel);
                sead::Vector3f angular_vel;
                body->getAngularVelocity(&angular_vel);
                sead::Vector3f desired_linear_vel;
                sead::Vector3f desired_angular_vel;
                body->computeVelocities(&desired_linear_vel, &desired_angular_vel, target_mtx);

                const f32 dist = (rail_pos - actor_pos).length();
                const f32 blend = sead::Mathf::clamp((dist - 1.0f) / 6.0f, 0.0f, 1.0f);
                const f32 inv_blend = 1.0f - blend;

                const f32 angular_len = desired_angular_vel.normalize();
                // Limit the target angular velocity to unit magnitude, keeping its direction.
                desired_angular_vel *= sead::Mathf::clampMax(sead::Mathf::abs(angular_len), 1.0f) *
                                       sead::Mathf::sign(angular_len);

                desired_angular_vel = angular_vel + (desired_angular_vel - angular_vel) * inv_blend;
                body->setAngularVelocity(desired_angular_vel);
            }
        }
    } else {
        if (rail_dist >= 0.0f && rail_dist < 1.0f)
            setFinished();
        else
            setFailed();
    }
}

void TrolleyGrabbedByMagnet::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

}  // namespace uking::ai
