#include "Game/Actor/AI/aiHorseFollow.h"

#include <limits>

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

HorseFollow::HorseFollow(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseFollow::~HorseFollow() = default;

bool HorseFollow::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: Both the ignore-player and leader flag masks are constant-folded.
void HorseFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    mNavMeshTargetIdx = -1;
    mFlags.makeAllZero();
    if (!*mIsAvoidNavMeshActor_s) {
        if (auto* nav = mActor->getNavMeshCharacter()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(mTargetActor_d, &accessor);
            if (auto* target = accessor.getNavMeshCharacter())
                mNavMeshTargetIdx = nav->addTarget(target);
        }
    }
    if (auto* horse = sead::DynamicCast<act::HorseBase>(mActor)) {
        if (*mCanIgnorePlayer_s && !horse->isIgnoringPlayer()) {
            horse->setIgnorePlayer(true);
            mFlags.set(Flag::EnabledIgnorePlayer);
        }
        if (horse->mLeaderLink == *mTargetActor_d)
            mFlags.set(Flag::FollowingLeader);
    }

    // Derived follow AIs must prepare their own target before choosing the first child.
    if (getRuntimeTypeInfo() == HorseFollow::getRuntimeTypeInfoStatic()) {
        updateFollowState();
        if (!getCurrentChild())
            changeChild("うろうろする");
    }
    mUpdateTargetPosTimer = 0.0f;
    mSuccessEndTimer = -1.0f;
    mPrevDistanceSq = 1.0e8f;
}

void HorseFollow::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: The horizontal projection multiplies the Z component one operation earlier.
void HorseFollow::calcFollowPos(sead::Vector3f* out, const sead::Vector3f& self_pos,
                                const sead::Vector3f& target_pos, const sead::Vector3f& target_vel,
                                const sead::Vector3f& self_dir) {
    out->set(target_pos);
    if (*mSideDistance_s > 0.0f) {
        auto dir = target_pos - self_pos;
        dir.normalize();
        auto side = self_dir - dir * dir.dot(self_dir);
        side.y = 0.0f;
        if (side.normalize() == 0.0f)
            side.setCross(self_dir, sead::Vector3f::ey);
        out->setScaleAdd(*mSideDistance_s, side, *out);
    }
    if (*mTargetVelocityDistanceSec_s > 0.0f)
        out->setScaleAdd(*mTargetVelocityDistanceSec_s * 30.0f, target_vel, *out);
}

bool HorseFollow::shouldStopOnChildEnd() {
    return true;
}

bool HorseFollow::shouldPassTargetPos() {
    return true;
}

const sead::Vector3f* HorseFollow::getSelfPositionOffsetLocal() {
    return mSelfPositionOffsetLocal_s;
}

// NON_MATCHING: codegen only. clang lays the frame out differently (the accessor and the
// temporary vectors end up 0x10 lower), saves two more floating-point registers and schedules a
// few sub-expressions differently; the control flow, the calls and the values stored are the same.
f32 HorseFollow::updateFollowState() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    auto* rideable = mActor->getRideableUnchecked();
    if (!rideable) {
        setFailed();
        return 1.0e8f;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(mTargetActor_d, &accessor)) {
        setFailed();
        return 1.0e8f;
    }

    if (nav_mesh && !*mIsAvoidNavMeshActor_s) {
        if (auto* target = accessor.getNavMeshCharacter()) {
            if (mNavMeshTargetIdx < 0)
                mNavMeshTargetIdx = nav_mesh->addTarget(target);
            else
                nav_mesh->setTargetAt(mNavMeshTargetIdx, target);
        }
    }

    sead::Vector3f self_pos = *getSelfPositionOffsetLocal();
    self_pos.mul(mActor->getMtx());

    const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
    const sead::Vector3f& target_vel = ksys::act::acc::getVelocity(accessor);

    sead::Vector3f self_dir;
    if (auto* cc = mActor->getCharacterController()) {
        self_dir = cc->mVelocity;
    } else {
        self_dir.set(mActor->getMtx().m[0][2], 0.0f, mActor->getMtx().m[2][2]);
        self_dir.normalize();
    }

    sead::Vector3f follow_pos;
    calcFollowPos(&follow_pos, self_pos, target_pos, target_vel, self_dir);

    f32 dist2 = (self_pos.x - follow_pos.x) * (self_pos.x - follow_pos.x) +
                (self_pos.z - follow_pos.z) * (self_pos.z - follow_pos.z);
    if (*mIsTargetPosEqualToLeaderPos_s && uking::act::hasBodyHitFromLink(mActor, mTargetActor_d))
        dist2 = 0.0f;

    auto* child = getCurrentChild();
    const f32 success_end_dist = *mDistanceSuccessEnd_s;
    if (success_end_dist >= 0.0f && dist2 < success_end_dist * success_end_dist) {
        const f32 velocity_threshold = *mTargetVelocitySuccessEnd_s;
        if (velocity_threshold < 0.0f ||
            target_vel.squaredLength() <= velocity_threshold * velocity_threshold) {
            if (*mSuccessEndDelays_s <= 0.0f)
                setFinished();
            else
                mSuccessEndTimer = 0.0f;
            return 1.0e8f;
        }
    }

    const f32 moving_toward2 = *mDistanceMovingToward_s * *mDistanceMovingToward_s;
    const f32 requesting_path2 = *mDistanceRequestingPath_s * *mDistanceRequestingPath_s;
    const f32 giving_up2 = *mDistanceGivingUp_s * *mDistanceGivingUp_s;

    auto* mgr = act::WildHorseMgr::instance();
    bool should_change = false;
    if (mFlags.isOn(Flag::FollowingLeader)) {
        if (mgr) {
            if (dist2 < moving_toward2) {
                mgr->release(&mEntry);
                should_change = true;
            } else if (dist2 < requesting_path2) {
                should_change = !mgr->request(&mEntry, 1);
            } else if (dist2 < giving_up2) {
                should_change = !mgr->request(&mEntry, 2);
            } else {
                mgr->release(&mEntry);
                should_change = true;
            }
        }
    }

    if (child && !child->isFinished() && !child->isFailed()) {
        if (isCurrentChild("追いかける(近い)"))
            child->setDynamicParam(follow_pos, "TargetPos");
        if (!child->isChangeable())
            return dist2;

        if (dist2 < moving_toward2 || should_change) {
            if (!isCurrentChild("追いかける(近い)"))
                return dist2;
            if (accessor.getRideGearMaybe() != 0)
                return dist2;

            const auto& as = rideable->mASController;
            if ((as.mRequestedGear != 0 ? as.mRequestedGear : as.mCurrentGear) == 0) {
                changeChild("うろうろする");
                return dist2;
            }

            const f32 avoid_dist = *mDistanceCheckAvoidance_s;
            if (avoid_dist >= 0.0f && dist2 < avoid_dist * avoid_dist) {
                auto* nm = mActor->getNavMeshCharacter();
                if (!nm)
                    return dist2;

                nm->mCS.lock();
                sead::Vector3f search_dir = nm->getSearchDirection();
                const sead::Vector3f move_dir = nm->getMoveDir();
                nm->mCS.unlock();

                search_dir.normalize();
                if (search_dir.dot(move_dir) < sead::Mathf::cos(0.1745f)) {
                    changeChild("うろうろする");
                    return dist2;
                }
            }
            return dist2;
        }

        if (dist2 < requesting_path2) {
            if (isCurrentChild("うろうろする")) {
                const auto& as = rideable->mASController;
                if ((as.mRequestedGear != 0 ? as.mRequestedGear : as.mCurrentGear) == 0) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(follow_pos, "TargetPos", -1);
                    pack.addActor(*mTargetActor_d, "TargetActor", -1);
                    pack.addFloat(*mDistanceKept_d, "DistanceKept", -1);
                    if (nav_mesh)
                        nav_mesh->resetSearchResult();
                    changeChild("追いかける(近い)", &pack);
                }
            }

            if (isCurrentChild("追いかける(遠い)")) {
                const f32 frames = *mUpdateTargetPosFramesNear_s;
                if (frames > 0.0f && mUpdateTargetPosTimer > frames) {
                    ksys::act::ai::InlineParamPack pack;
                    sead::Vector3f pos;
                    if (shouldPassTargetPos())
                        pos = follow_pos;
                    else
                        pos.set(std::numeric_limits<f32>::quiet_NaN(),
                                std::numeric_limits<f32>::quiet_NaN(),
                                std::numeric_limits<f32>::quiet_NaN());
                    pack.addVec3(pos, "TargetPos", -1);
                    changeChild("追いかける(遠い)", &pack);
                    mUpdateTargetPosTimer = 0.0f;
                } else if ((nav_mesh->mFlags & 0x41000) == 0) {
                    ksys::Timer::update(&mUpdateTargetPosTimer, 1.0f);
                }
            }
            return dist2;
        }

        if (dist2 < giving_up2) {
            bool update;
            if (!isCurrentChild("追いかける(遠い)")) {
                update = true;
            } else {
                const f32 frames = *mUpdateTargetPosFrames_s;
                update = frames > 0.0f && frames < mUpdateTargetPosTimer;
            }

            if (update) {
                ksys::act::ai::InlineParamPack pack;
                sead::Vector3f pos;
                if (shouldPassTargetPos())
                    pos = follow_pos;
                else
                    pos.set(std::numeric_limits<f32>::quiet_NaN(),
                            std::numeric_limits<f32>::quiet_NaN(),
                            std::numeric_limits<f32>::quiet_NaN());
                pack.addVec3(pos, "TargetPos", -1);
                pack.addBool(false, "HasToResetAtFirst", -1);
                changeChild("追いかける(遠い)", &pack);
                mUpdateTargetPosTimer = 0.0f;
            } else if ((nav_mesh->mFlags & 0x41000) == 0) {
                ksys::Timer::update(&mUpdateTargetPosTimer, 1.0f);
            }
            return dist2;
        }

        setFailed();
        return dist2;
    }

    if (shouldStopOnChildEnd()) {
        setAnimalGear(rideable, 0, 0);
        if (nav_mesh)
            nav_mesh->resetSearchResult();
    }

    if (child && child->isFailed()) {
        setFailed();
        return dist2;
    }

    if (dist2 < moving_toward2 || should_change) {
        changeChild("うろうろする");
        return dist2;
    }

    if (dist2 < requesting_path2) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(follow_pos, "TargetPos", -1);
        pack.addActor(*mTargetActor_d, "TargetActor", -1);
        pack.addFloat(*mDistanceKept_d, "DistanceKept", -1);
        changeChild("追いかける(近い)", &pack);
        return dist2;
    }

    if (dist2 < giving_up2) {
        ksys::act::ai::InlineParamPack pack;
        sead::Vector3f pos;
        if (shouldPassTargetPos())
            pos = follow_pos;
        else
            pos.set(std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                    std::numeric_limits<f32>::quiet_NaN());
        pack.addVec3(pos, "TargetPos", -1);
        changeChild("追いかける(遠い)", &pack);
        mUpdateTargetPosTimer = 0.0f;
        return dist2;
    }

    setFailed();
    return dist2;
}

void HorseFollow::loadParams_() {
    getStaticParam(&mDistanceSuccessEnd_s, "DistanceSuccessEnd");
    getStaticParam(&mDistanceMovingToward_s, "DistanceMovingToward");
    getStaticParam(&mDistanceRequestingPath_s, "DistanceRequestingPath");
    getStaticParam(&mDistanceGivingUp_s, "DistanceGivingUp");
    getStaticParam(&mDistanceThresholdCry_s, "DistanceThresholdCry");
    getStaticParam(&mDistanceCheckAvoidance_s, "DistanceCheckAvoidance");
    getStaticParam(&mTargetVelocitySuccessEnd_s, "TargetVelocitySuccessEnd");
    getStaticParam(&mUpdateTargetPosFrames_s, "UpdateTargetPosFrames");
    getStaticParam(&mUpdateTargetPosFramesNear_s, "UpdateTargetPosFramesNear");
    getStaticParam(&mSuccessEndDelays_s, "SuccessEndDelays");
    getStaticParam(&mSideDistance_s, "SideDistance");
    getStaticParam(&mTargetVelocityDistanceSec_s, "TargetVelocityDistanceSec");
    getStaticParam(&mIsAvoidNavMeshActor_s, "IsAvoidNavMeshActor");
    getStaticParam(&mIsTargetPosEqualToLeaderPos_s, "IsTargetPosEqualToLeaderPos");
    getStaticParam(&mCanIgnorePlayer_s, "CanIgnorePlayer");
    getStaticParam(&mSelfPositionOffsetLocal_s, "SelfPositionOffsetLocal");
    getDynamicParam(&mDistanceKept_d, "DistanceKept");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
