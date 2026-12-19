#include "Game/Actor/Action/actionBattleCloseDangerAvoidRun.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

BattleCloseDangerAvoidRun::BattleCloseDangerAvoidRun(const InitArg& arg)
    : BattleCloseExplosivesAvoidRun(arg) {}

BattleCloseDangerAvoidRun::~BattleCloseDangerAvoidRun() = default;

void BattleCloseDangerAvoidRun::loadParams_() {
    BattleCloseExplosivesAvoidRun::loadParams_();
    getStaticParam(&mAvoidSubAngle_s, "AvoidSubAngle");
}

// In addition to the offset that keeps the actor away from nearby explosives, this steers the actor
// sideways around its target while the target is looking at it.
// NON_MATCHING: codegen only. Our build negates the scaled gravity direction with a plain negation
// instead of rematerialising the negation together with the scaling, keeps the movement speed
// loaded across the length check instead of reloading it, and assigns a few stack slots
// differently; the gravity direction, the direction to the target, the evade direction, the
// length clamp and the offset are otherwise the same.
void BattleCloseDangerAvoidRun::calcAvoidNearbyActorsOffset(sead::Vector3f* offset) {
    BattleCloseExplosivesAvoidRun::calcAvoidNearbyActorsOffset(offset);

    auto* actor = mActor;
    if (!actor)
        return;

    auto* enemy_target_link = uking::ai::getEnemyTargetLink(actor);
    if (!enemy_target_link)
        return;
    if (!ksys::act::isPlayerProfile(enemy_target_link))
        return;

    const sead::Vector3f front_dir = actor->getMtx().getBase(2);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(enemy_target_link, &accessor);
    const sead::Vector3f target_front = accessor.getActorMtx().getBase(2);

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);

    sead::Vector3f up_dir = gravity * 0.0011111111f;
    const f32 gravity_length = up_dir.length();
    up_dir = -up_dir;
    if (gravity_length > 0.0f)
        up_dir *= 1.0f / gravity_length;
    if (gravity_length < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::zero;

    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();

    sead::Vector3f to_target = *mTargetPos_d - actor_pos;
    const f32 dist = to_target.normalize();

    // The target only has to be avoided while it is facing the actor within the configured angle.
    if (target_front.dot(to_target) >= sead::Mathf::cos(*mAvoidSubAngle_s))
        return;

    // Direction from the actor to the point halfway between it and the target.
    const sead::Vector3f mid_pos = actor_pos + to_target * dist * 0.5f;
    sead::Vector3f dir = mid_pos - actor_pos;
    dir.normalize();

    // Move sideways around the target: the offset is perpendicular to the direction to it and to
    // the actor's up direction.
    sead::Vector3f evade_dir = dir.cross(up_dir);
    evade_dir.normalize();

    // Pick the side the actor is facing away from; only the horizontal components matter.
    if (front_dir.x * to_target.z - front_dir.z * to_target.x > 0.0f)
        evade_dir = -evade_dir;

    sead::Vector3f avoid_offset = evade_dir * 5.0f;
    avoid_offset *= *mSpeed_s;

    const f32 max_length = *mSpeed_s * 2.0f;
    if (avoid_offset.length() > max_length) {
        const f32 length = avoid_offset.length();
        if (length > 0.0f)
            avoid_offset *= max_length / length;
    }

    *offset += avoid_offset;
}

}  // namespace uking::action
