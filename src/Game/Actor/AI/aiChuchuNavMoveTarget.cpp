#include "Game/Actor/AI/aiChuchuNavMoveTarget.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

ChuchuNavMoveTarget::ChuchuNavMoveTarget(const InitArg& arg) : NavMoveTarget(arg) {}

ChuchuNavMoveTarget::~ChuchuNavMoveTarget() = default;

bool ChuchuNavMoveTarget::init_(sead::Heap* heap) {
    return NavMoveTarget::init_(heap);
}

void ChuchuNavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMoveTarget::enter_(params);

    if (*mWallHitTime_s * 0.5f > 0.0f)
        mRefPosVibrateChecker.mHistoryInterval = *mWallHitTime_s * 0.5f;
    if (*mWallHitTime_s > 0)
        mRefPosVibrateChecker.mStuckTime = *mWallHitTime_s;
    mRefPosVibrateChecker.reset();
}

void ChuchuNavMoveTarget::leave_() {
    NavMoveTarget::leave_();
}

void ChuchuNavMoveTarget::loadParams_() {
    NavMoveTarget::loadParams_();
    getStaticParam(&mWallHitTime_s, "WallHitTime");
}

void ChuchuNavMoveTarget::calc_() {
    NavMoveTarget::calc_();

    // GoStraight: the target position is known directly.
    if (isCurrentChild("直進")) {
        sead::Vector3f actor_pos;
        mActor->getMtx().getTranslation(actor_pos);
        sead::Vector3f target_pos;
        copyTargetPos(&target_pos);

        sead::Vector3f dir = target_pos - actor_pos;
        dir.y = 0.0f;
        dir.normalize();

        sead::Vector3f front_dir;
        uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);
        // Treat the actor as facing the target when the angle is within 20 degrees.
        if (dir.dot(front_dir) >= 0.9396926f)
            uking::act::updateRefPosVibrateChecker(&mRefPosVibrateChecker, actor_pos);
        else
            mRefPosVibrateChecker.reset();

        if (getCurrentChild()->isChangeable() && mRefPosVibrateChecker.mStuckTimer <= 0.0f) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("ジャンプ", &pack);
        }
        return;
    }

    // Move: follow the nav mesh direction, falling back to the direction of the target.
    if (isCurrentChild("移動")) {
        sead::Vector3f actor_pos;
        mActor->getMtx().getTranslation(actor_pos);
        sead::Vector3f target_pos;
        copyTargetPos(&target_pos);

        sead::Vector3f dir;
        if (auto* nav_mesh = mActor->getNavMeshCharacter()) {
            nav_mesh->mCS.lock();
            dir = nav_mesh->getSearchDirection();
            nav_mesh->mCS.unlock();
            dir.y = 0.0f;
            if (dir.x == 0.0f && dir.z == 0.0f) {
                nav_mesh->mCS.lock();
                dir = nav_mesh->getMoveDir();
                nav_mesh->mCS.unlock();
            }
        } else {
            dir = target_pos - actor_pos;
            dir.y = 0.0f;
        }
        const f32 dist = dir.normalize();

        sead::Vector3f front_dir;
        uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);
        // Treat the actor as facing the target when the angle is within 20 degrees.
        if (dir.dot(front_dir) >= 0.9396926f)
            uking::act::updateRefPosVibrateChecker(&mRefPosVibrateChecker, actor_pos);
        else
            mRefPosVibrateChecker.reset();

        if (getCurrentChild()->isChangeable() && mRefPosVibrateChecker.mStuckTimer <= 0.0f) {
            sead::Vector3f jump_pos = target_pos;
            if (mActor->getNavMeshCharacter())
                jump_pos = actor_pos + dir * (dist * 5.0f);

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(jump_pos, "TargetPos", -1);
            changeChild("ジャンプ", &pack);
        }
        return;
    }

    mRefPosVibrateChecker.reset();
}

}  // namespace uking::ai
