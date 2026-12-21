#include "Game/Actor/Action/actionLastBossNormalWarp.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking::action {

namespace {
/// Distance from the boss's home position below which the boss is warped home instead of to the
/// ground next to it.
constexpr f32 cWarpHomeMaxDist = 150.0f;
/// How much further away than the second candidate the best candidate ground point may be for the
/// second candidate to be picked instead.
constexpr f32 cOtherPointDistRatio = 1.3f;
/// The second candidate ground point is picked when the random roll (0 to 99) is at least this.
constexpr s32 cOtherPointMinRoll = 80;
/// The warp destination is lowered by this much after it was moved onto the ground.
constexpr f32 cGroundSnapOffset = 1.04f;
/// The random angle the ground samples are rotated by is picked from this range (a quarter turn).
constexpr f32 cSampleAngleRange = 1.5707964f;
/// The ground samples are spread evenly over a full turn.
constexpr f32 cFullTurn = 6.2831855f;
}  // namespace

LastBossNormalWarp::LastBossNormalWarp(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossNormalWarp::~LastBossNormalWarp() {
    // Restore the system group handler the instance was created with, in case the action replaced
    // it with the player's one while warping through the air wall.
    if (auto* physics = getActor()->getPhysics())
        physics->assignSystemGroupHandler(physics->getSystemGroupHandler(0));
}

// NON_MATCHING: only the code generation differs: the loop-invariant vertical component of the
// sample direction (from sead::Vector3f::zero) is reloaded inside the loop instead of being
// hoisted into the loop preheader together with its square, the executeQuery calls are
// devirtualized instead of going through the vtable, and the register pressure that results from
// this moves the loop constants to different stack slots and schedules the setup stores in a
// different order.
void LastBossNormalWarp::sampleWarpGroundPoints(f32 radius,
                                                sead::SafeArray<sead::Vector3f, 8>& points) {
    const f32 offset_length = *mOffsetLength_s;

    ksys::phys::SphereCast radial_cast(
        ksys::phys::ContactLayer::EntityNPC_NoHitPlayer, ksys::phys::GroundHit::HitAll, nullptr,
        0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero, radius,
        sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
    auto* radial_info = radial_cast.getContactPointInfo();
    radial_info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
    radial_info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
    radial_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
    radial_info->subscribeLayer(ksys::phys::ContactLayer::EntityAirWall);

    ksys::phys::SphereCast ground_cast(
        ksys::phys::ContactLayer::EntityNPC_NoHitPlayer, ksys::phys::GroundHit::HitAll, nullptr,
        0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero, radius,
        sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);
    auto* ground_info = ground_cast.getContactPointInfo();
    ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
    ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
    ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
    ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityAirWall);

    // The ground is sampled around this point instead of #mWarpPos so that the samples are not
    // pushed through the floor by the vertical offset.
    const sead::Vector3f center(mWarpPos.x, mWarpPos.y + (*mOffsetY_s + radius), mWarpPos.z);
    const f32 base_angle = sead::GlobalRandom::instance()->getF32() * cSampleAngleRange;

    // The samples are placed on a circle around the warp position, one every eighth of a turn.
    for (s32 i = 8; i > 0; --i) {
        const f32 angle = base_angle + static_cast<f32>(i) * cFullTurn * 0.125f;
        // The sample direction lies in the horizontal plane.
        sead::Vector3f dir(sead::Mathf::cos(angle), sead::Vector3f::zero.y,
                           sead::Mathf::sin(angle));
        dir.normalize();

        sead::Vector3f start = center + dir * radius;
        start.y += radius * 0.5f;
        radial_cast.setStartAndDisplacementScaled(start, dir, offset_length);

        sead::Vector3f& point = points[i - 1];
        if (radial_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
            radial_info->begin().getHitPosition(&point, radial_cast);
            point -= center;
        } else {
            point = dir * offset_length;
        }

        if (shouldSnapWarpPosToGround()) {
            sead::Vector3f snap_start = mWarpPos + point;
            snap_start.y += radius + 4.0f;
            ground_cast.setStartAndDisplacementScaled(snap_start, -sead::Vector3f::ey,
                                                      radius + 10.0f);

            if (ground_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
                sead::Vector3f contact_pos;
                ground_info->begin().getPointPosition(
                    &point, ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                for (auto it = ground_info->begin(); it != ground_info->end(); ++it) {
                    ground_info->begin().getPointPosition(
                        &contact_pos, ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                    if (point.y <= contact_pos.y)
                        point = contact_pos;
                }
                point.y -= cGroundSnapOffset;
                point -= mWarpPos;
            }
        }
    }
}

bool LastBossNormalWarp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: only the code generation differs: the stack slots of the ground sampling and
// sphere cast locals are laid out differently (frame size 0x210 instead of 0x1e0), which moves
// every stack access and changes which values are kept in registers across the physics queries,
// and the warp region corners are computed from the rotation matrix with a different operation
// order and store merging.
void LastBossNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = getActor()->getCharacterController();
    if (!cc)
        return;

    if (auto* physics = getActor()->getPhysics()) {
        if (*mDisableAirWallHit_s) {
            physics->enableContactLayer(ksys::phys::ContactLayer::EntityAirWall);

            if (physics->getCharacterController()) {
                // Use the player's system group handler so that the boss keeps colliding with the
                // player while it passes through the air wall.
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);
                if (accessor.hasProc()) {
                    if (auto* handler = ksys::act::acc::getSystemGroupHandler(accessor, 0))
                        physics->setAssignedSystemGroupHandler(handler, 0);
                }

                physics->getCharacterController()->setContactAll();
            }
        }

        if (*mDisableGroundHit_s) {
            physics->enableContactLayer(ksys::phys::ContactLayer::EntityGround);
            physics->enableContactLayer(ksys::phys::ContactLayer::EntityHitOnlyGround);
        }

        physics->enableContactLayer(ksys::phys::ContactLayer::EntityGroundObject);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntityGroundRough);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntityObject);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
        physics->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    }

    // The boss must neither be pushed around nor be able to push anything while it warps.
    cc->clearNoCollisionResponse(false);
    cc->clearImpulseAccumulationDisabled(false);
    cc->clearIgnoreImpulses(false);

    uking::act::removeTgtRigidBodiesFromWorld(getActor());

    mWarpProgress = 0.0f;
    mWarpTime = *mWarpTime_s + *mWarpTime_s * sead::GlobalRandom::instance()->getF32();
    mWarpTimer.reset(mWarpTime);

    auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(getActor());
    sead::Vector3f home_pos = sead::Vector3f::zero;
    mIsWarpToHome = false;
    mIsPhysicsRestored = false;
    if (site_boss)
        home_pos = site_boss->mHomePos;
    else
        getActor()->getHomePos(&home_pos);

    sead::Matrix34f mtx;
    if (auto* compound_mgr = ksys::phys::System::instance()->getStaticCompoundMgr()) {
        auto* group = compound_mgr->getBodyGroup(0);
        mtx = compound_mgr->getTransformedMatrix(group, sead::Matrix34f::ident);
    }

    // The four corners of the region around the boss's home position in which the warp
    // destination has to lie: two of them are placed along the chase distance and the other two
    // along the same distance with the vertical component negated.
    sead::Vector3f base = *mChaseDistOffset_s;
    base.rotate(mtx);
    base += home_pos;

    const sead::Vector3f chase_dist = *mChaseDist_s;
    sead::Vector3f dir = chase_dist;
    dir.rotate(mtx);
    sead::Vector3f dir_flipped(chase_dist.x, -chase_dist.y, chase_dist.z);
    dir_flipped.rotate(mtx);

    const sead::Vector3f corner_xz_max = base + dir;
    const sead::Vector3f corner_xz_min = base - dir;
    const sead::Vector3f corner_y_min = base + dir_flipped;
    const sead::Vector3f corner_y_max = base - dir_flipped;

    mWarpPos = *mTargetPos_d;
    mWarpTargetPos = *mTargetPos_d;
    if (!*mIsChasePlayer_s)
        mWarpPos = getActor()->getMtx().getTranslation();

    mWarpOffset = sead::Vector3f::zero;

    if (*mIsReturnHome_d) {
        mIsWarpToHome = true;

        if (*mIsEscapeFromPlayer_s) {
            // Warp to the far side of the home position, away from where the boss is now.
            sead::Vector3f away = home_pos - mWarpPos;
            away.y = 0.0f;
            away.normalize();

            sead::Vector3f offset(chase_dist.x * (away.x < 0.0f ? -0.8f : 0.8f),
                                  chase_dist.y * 0.6f,
                                  chase_dist.z * (away.z < 0.0f ? -0.8f : 0.8f));
            offset.rotate(mtx);
            mWarpPos = home_pos + offset;
        } else {
            mWarpPos = home_pos + *mHomePosOffset_s;
        }
    }

    // Cleared by checkWarpGroundPoints as soon as one of the sampled ground points is inside the
    // warp region.
    bool no_ground_point_inside = true;

    if (!mIsWarpToHome) {
        sead::SafeArray<sead::Vector3f, 8> points;

        f32 far_dist = 0.0f;
        f32 other_dist = 0.0f;
        const sead::Vector3f center = mWarpPos;
        s32 far_idx = -1;
        s32 other_idx = -1;

        sampleWarpGroundPoints(*mCheckShapeRadius_s * 0.5f, points);
        checkWarpGroundPoints(&no_ground_point_inside, &far_idx, &other_idx, &far_dist, &other_dist,
                              center, corner_xz_max, corner_xz_min, corner_y_min, corner_y_max,
                              &points);

        if (far_dist <= *mCheckShapeRadius_s) {
            // No acceptable ground point was found close to the warp destination; sample the
            // ground over a wider area and try again.
            sampleWarpGroundPoints(*mCheckShapeRadius_s * 0.75f, points);
            checkWarpGroundPoints(&no_ground_point_inside, &far_idx, &other_idx, &far_dist,
                                  &other_dist, center, corner_xz_max, corner_xz_min, corner_y_min,
                                  corner_y_max, &points);

            if (far_dist <= *mCheckShapeRadius_s) {
                // No usable ground point was found either, so ignore the samples and warp
                // relative to the boss's current position instead.
                far_idx = -1;
                mWarpOffset = getActor()->getMtx().getTranslation() - mWarpPos;
            }
        }

        if (far_idx >= 0) {
            // Sometimes pick the second candidate so that the boss does not always warp to the
            // same relative position.
            if (far_dist <= other_dist * cOtherPointDistRatio &&
                sead::GlobalRandom::instance()->getU32(100) >= cOtherPointMinRoll &&
                other_idx >= 0) {
                far_idx = other_idx;
            }

            mWarpOffset = points[far_idx];
            if (!shouldSnapWarpPosToGround())
                mWarpOffset.y = getWarpPosHeightOffset();
        }
    }

    sead::Vector3f warp_target = mWarpPos + mWarpOffset;

    if (!*mDisableGroundHit_s) {
        const f32 radius = *mCheckShapeRadius_s - 0.5f;

        // Pull the warp destination back to the surface of a sphere around the boss's current
        // position if the straight path to the destination is blocked.
        ksys::phys::SphereCast cast(
            ksys::phys::ContactLayer::EntityNPC_NoHitPlayer, ksys::phys::GroundHit::HitAll, nullptr,
            0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero, radius,
            sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

        auto* info = cast.getContactPointInfo();
        info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
        info->subscribeLayer(ksys::phys::ContactLayer::EntityAirWall);

        const sead::Vector3f& actor_pos = getActor()->getMtx().getTranslation();
        const sead::Vector3f from(actor_pos.x, actor_pos.y + radius + 1.0f, actor_pos.z);
        const sead::Vector3f to(warp_target.x, warp_target.y + radius + 1.0f, warp_target.z);
        cast.setStartAndEnd(from, to);

        if (cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
            sead::Vector3f hit_pos;
            info->begin().getHitPosition(&hit_pos, cast);

            sead::Vector3f dir = hit_pos - from;
            const f32 dist = dir.normalize();
            if (dist >= radius) {
                sead::Vector3f pos = from + dir * (dist - radius);
                pos.y -= radius + 1.0f;
                warp_target = pos;
            }
        }

        if (shouldSnapWarpPosToGround()) {
            // Cast a sphere straight down onto the warp destination to find the ground it stands
            // on and put the boss on the highest contact point.
            ksys::phys::SphereCast ground_cast(
                ksys::phys::ContactLayer::EntityNPC_NoHitPlayer, ksys::phys::GroundHit::HitAll,
                nullptr, 0x80, ksys::phys::ShapeCast::Mode::StopAtFirstHit, sead::Vector3f::zero,
                radius, sead::SafeString::cEmptyString, ksys::phys::LowPriority::No);

            auto* ground_info = ground_cast.getContactPointInfo();
            ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
            ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
            ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
            ground_info->subscribeLayer(ksys::phys::ContactLayer::EntityAirWall);

            const sead::Vector3f from(warp_target.x, warp_target.y + radius + 4.0f, warp_target.z);
            ground_cast.setStartAndDisplacementScaled(from, -sead::Vector3f::ey, radius + 10.0f);

            if (ground_cast.executeQuery(ksys::phys::ShapeCast::WeldClosestPoints::Yes)) {
                // The position is always taken from the first contact point.
                sead::Vector3f contact_pos;
                auto it = ground_info->begin();
                it.getPointPosition(&contact_pos,
                                    ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                for (it = ground_info->begin(); it != ground_info->end(); ++it) {
                    ground_info->begin().getPointPosition(
                        &contact_pos, ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                    if (warp_target.y <= contact_pos.y)
                        warp_target = contact_pos;
                }
                warp_target.y -= cGroundSnapOffset;
            }
        }
    }

    if (*mIsForceWarp_d || *mIsUseChangePos_s) {
        if (mIsWarpToHome) {
            mWarpPos = warp_target;
        } else if ((home_pos - mWarpPos).length() < cWarpHomeMaxDist && no_ground_point_inside) {
            // The boss is about to warp to the ground next to its home position, so warp it home
            // instead.
            mIsWarpToHome = true;
            mWarpTargetPos = mWarpPos;
            warpActorToPosition(cc, home_pos + *mHomePosOffset_s);
        } else {
            warpActorToPosition(cc, mWarpPos);
        }
    } else if (mIsWarpToHome) {
        mWarpPos = warp_target;
    }

    mSkipNextCalc = true;
}

void LastBossNormalWarp::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossNormalWarp::loadParams_() {
    getStaticParam(&mOffsetLength_s, "OffsetLength");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mCheckShapeRadius_s, "CheckShapeRadius");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getStaticParam(&mIsEscapeFromPlayer_s, "IsEscapeFromPlayer");
    getStaticParam(&mIsWarpAtGround_s, "IsWarpAtGround");
    getStaticParam(&mIsChasePlayer_s, "IsChasePlayer");
    getStaticParam(&mDisableGroundHit_s, "DisableGroundHit");
    getStaticParam(&mDisableAirWallHit_s, "DisableAirWallHit");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getStaticParam(&mHomePosOffset_s, "HomePosOffset");
    getDynamicParam(&mIsReturnHome_d, "IsReturnHome");
    getDynamicParam(&mIsForceWarp_d, "IsForceWarp");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mIsKeepDisableDraw_d, "IsKeepDisableDraw");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LastBossNormalWarp::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
