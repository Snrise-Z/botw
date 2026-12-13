#include "Game/Actor/Action/actionApplyMoveImpulse.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

ApplyMoveImpulse::ApplyMoveImpulse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ApplyMoveImpulse::~ApplyMoveImpulse() = default;

bool ApplyMoveImpulse::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ApplyMoveImpulse::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsImpulseApplied = false;
    _31 = 0;
    mFlags.set(Flag::Changeable);
}

void ApplyMoveImpulse::leave_() {
    ksys::act::ai::Action::leave_();
}

void ApplyMoveImpulse::loadParams_() {
    getStaticParam(&mFellImpRate_s, "FellImpRate");
    getStaticParam(&mFellRotRate_s, "FellRotRate");
}

// NON_MATCHING: the logic and the operations performed are identical; clang schedules the
// inlined 3x3 matrix inversion and the direction projection differently and allocates the
// intermediate values to different registers (adding a few register moves), which also shifts
// the stack slots of the locals. Codegen only.
void ApplyMoveImpulse::calc_() {
    auto* actor = getActor();
    auto* body = actor->getMainBody();
    if (!body)
        return;

    sead::Vector3f lin_vel;
    body->getLinearVelocity(&lin_vel);
    sead::Vector3f ang_vel;
    body->getAngularVelocity(&ang_vel);

    const f32 lin_speed = lin_vel.length();
    const f32 ang_speed = ang_vel.length();
    const bool at_rest = lin_speed <= 0.01f && ang_speed <= 0.01f;

    ksys::act::ActorLinkConstDataAccess accessor;

    bool is_player = false;
    bool is_climbing = false;
    sead::Vector3f contact_pos = sead::Vector3f::zero;
    sead::Vector3f contact_vel = sead::Vector3f::zero;

    if (auto* info = body->getContactPointInfo(); info && info->getNumContactPoints() != 0) {
        auto it = info->begin();
        const auto end = info->end();
        while (it != end) {
            auto* point = it.getPoint();
            auto* other = point->body_b;
            if (other && other->getMotionType() != ksys::phys::MotionType::Fixed) {
                if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(other->getUserTag())) {
                    tag->acquireActor(&accessor);
                    if (accessor.hasProc() && ksys::act::isPlayerProfile(accessor)) {
                        is_player = true;
                        is_climbing = uking::act::PlayerBase::isClimbingMaybe(accessor);
                        contact_pos = it.getPointPosition(
                            ksys::phys::ContactPointInfo::Iterator::Point::BodyA);
                        other->getPointVelocity(&contact_vel, contact_pos);
                        break;
                    }
                }
            }

            do {
                ++it;
            } while (it != end &&
                     it.getPoint()->flags.isOn(ksys::phys::ContactPoint::Flag::Invalid));
        }
    }

    if (!at_rest)
        return;

    if (!is_player || !is_climbing) {
        mIsImpulseApplied = false;
        return;
    }

    if (mIsImpulseApplied)
        return;

    mIsImpulseApplied = true;

    const sead::Matrix34f& mtx = actor->getMtx();
    sead::Matrix34f inv_mtx = mtx;
    inv_mtx.invert33();

    sead::Vector3f dir = mtx.getTranslation() - contact_pos;
    dir.rotate(inv_mtx);
    dir.y = 0.0f;
    dir.rotate(mtx);
    dir.normalize();

    sead::Vector3f side_dir;
    uking::ai::calcHorizontalSideDir(&side_dir, body, dir);

    const f32 mass = body->getMass();
    body->applyLinearImpulse(dir * mass * *mFellImpRate_s);
    body->applyAngularImpulse(side_dir * mass * *mFellRotRate_s);
}

}  // namespace uking::action
