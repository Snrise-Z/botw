#include "Game/Actor/Action/actionArrowSkyShootMove.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

ArrowSkyShootMove::ArrowSkyShootMove(const InitArg& arg) : ArrowShootMove(arg) {}

ArrowSkyShootMove::~ArrowSkyShootMove() = default;

void ArrowSkyShootMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ArrowShootMove::enter_(params);
    mState = 0;
}

void ArrowSkyShootMove::leave_() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
    ArrowShootMove::leave_();
}

void ArrowSkyShootMove::loadParams_() {
    ArrowShootMove::loadParams_();
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mSkyShootDist_s, "SkyShootDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mPosOffset_d, "PosOffset");
}

void ArrowSkyShootMove::calc_() {
    ArrowShootMove::calc_();
}

// NON_MATCHING: the logic and the generated instructions are identical, but the compiler keeps a
// different set of temporaries live across the raycast, which changes the stack frame size and the
// assignment of values to registers.
void ArrowSkyShootMove::updateMove() {
    switch (mState) {
    case 0: {
        // Shoot straight until the arrow is far enough away from the shooter.
        ArrowShootMove::updateMove();

        if (getActor() == nullptr)
            break;

        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mShootPos.x;
        const f32 dy = actor_pos.y - mShootPos.y;
        const f32 dz = actor_pos.z - mShootPos.z;
        if (sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz) < *mSkyShootDist_s)
            break;

        mTimer.reset(*mInterval_s);
        getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
        mGroundPos = getActor()->getMtx().getTranslation();
        mState = 1;
        break;
    }

    case 1:
        // While falling the arrow is put on the ground under the target and then pushed towards it.
        if (auto* body = getActor()->getMainBody())
            body->setLinearVelocity(sead::Vector3f::zero);

        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon()) {
            sead::Vector3f dir = -sead::Vector3f::ey;
            if (mTargetActor_d != nullptr) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(mTargetActor_d, &accessor);
                if (accessor.hasProc()) {
                    sead::Vector3f start = accessor.getActorMtx().getTranslation();
                    start += *mPosOffset_d;

                    sead::Vector3f end = start;
                    end.y += *mAtRange_d;

                    mGroundPos = end;
                    sead::Vector3f hit_pos;
                    if (raycastGround(&hit_pos, start, end))
                        mGroundPos = hit_pos;

                    sead::Matrix34f mtx = getActor()->getMtx();
                    mtx.setTranslation(mGroundPos);
                    getActor()->setMtx(mtx, false, true);

                    if (auto* body = getActor()->getMainBody())
                        body->setPosition(mGroundPos, ksys::phys::PropagateToLinkedMotions{true});

                    const sead::SafeString atk_name = uking::act::getStr_Atk();
                    if (auto* body_set = getActor()->getPhysics()->findBodyGroupByName(atk_name)) {
                        const s32 index = body_set->findBodyIndexByHavokName("AtkEnemyBody");
                        if (static_cast<u32>(index) <
                            static_cast<u32>(body_set->getRigidBodies().size())) {
                            if (auto* body = body_set->getRigidBody(index))
                                body->setPosition(mGroundPos,
                                                  ksys::phys::PropagateToLinkedMotions{true});
                        }
                    }

                    dir = start - mGroundPos;
                    dir.normalize();
                }
            }

            mAimDir = dir;
            getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
            mState = 3;
        }
        break;

    case 3:
        ArrowShootMove::updateMove();
        break;
    }
}

bool ArrowSkyShootMove::raycastGround(sead::Vector3f* hit_pos, const sead::Vector3f& start,
                                      sead::Vector3f end) {
    ksys::phys::RayCastBodyQuery query(uking::act::getSystemGroupHandlerFromProcLink(
                                           mTargetActor_d, ksys::phys::ContactLayerType::Entity),
                                       ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    query.setStartAndEnd(start, end);

    if (!query.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return false;

    query.getHitPosition(hit_pos);
    return true;
}

bool ArrowSkyShootMove::shouldStartFall() {
    if (mState != 3)
        return false;

    sead::Vector3f diff = mGroundPos;
    diff -= getActor()->getMtx().getTranslation();
    return sead::Mathf::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) >=
           2.0f * *mAtRange_d;
}

bool ArrowSkyShootMove::checkHit(sead::Vector3f* hit_pos, bool* is_hit, bool* hit_ground,
                                 sead::Vector3f* out_velocity) {
    if (mState != 3)
        return false;

    return ArrowShootMove::checkHit(hit_pos, is_hit, hit_ground, out_velocity);
}

}  // namespace uking::action
