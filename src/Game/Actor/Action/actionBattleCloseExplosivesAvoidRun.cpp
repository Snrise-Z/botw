#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRun.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiIsExplosivesEnemyAIActorFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::action {

BattleCloseExplosivesAvoidRun::BattleCloseExplosivesAvoidRun(const InitArg& arg)
    : BattleCloseMoveAction(arg) {
    mDamageCallback.mAction = this;
}

BattleCloseExplosivesAvoidRun::~BattleCloseExplosivesAvoidRun() = default;

void BattleCloseExplosivesAvoidRun::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveAction::enter_(params);
    playAS("Run", true, 0, 0, -1.0f);
}

void BattleCloseExplosivesAvoidRun::leave_() {
    BattleCloseMoveAction::leave_();

    // The callback is only deregistered if it is still registered.
    if (auto* mgr = mActor->getDamageMgr()) {
        if (mDamageCallback.mDamageManager)
            mgr->removeDamageCallback(&mDamageCallback);
    }
}

void BattleCloseExplosivesAvoidRun::loadParams_() {
    AvoidingCloseMoveActionBase::loadParams_();
    getStaticParam(&mDamageIgnoreDist_s, "DamageIgnoreDist");
}

// Calculates an offset that steers the actor away from any nearby actor that carries explosives.
// While such an actor is close, the damage callback is registered so that damage from explosive
// sources that are too far away no longer interrupts the action.
// NON_MATCHING: codegen only. Our build materialises the two limits of the proximity tests outside
// the loop and spills the actor's up direction to the stack, whereas the original rematerialises
// the limits inside the loop and spills the direction to the target instead; the vector
// arithmetic, the proximity tests, the offset and the damage callback handling are identical.
void BattleCloseExplosivesAvoidRun::calcAvoidNearbyActorsOffset(sead::Vector3f* offset) {
    AvoidingCloseMoveBase::calcAvoidNearbyActorsOffset(offset);

    auto* actor = mActor;
    if (!actor)
        return;

    auto* awareness = actor->getAwareness();
    if (!awareness)
        return;

    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();

    sead::Vector3f to_target = *mTargetPos_d - actor_pos;
    to_target.normalize();

    sead::Vector3f up_dir;
    uking::act::getActorGravity(&up_dir, actor);
    up_dir *= 0.0011111111f;
    up_dir = -up_dir;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::zero;

    auto& pool = awareness->getSourcePool();
    ai::IsExplosivesEnemyAIActorFilter filter;

    bool found_explosive = false;
    bool has_offset = false;

    while (auto* source = pool.getNextSource(&filter)) {
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&source->getTargetLink(), &accessor);
            if (accessor.checkFlag2(0x1e))
                continue;
        }

        const sead::Vector3f source_pos = source->getMtx().getTranslation();

        const f32 dx = source_pos.x - actor_pos.x;
        const f32 dz = source_pos.z - actor_pos.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) > 10.0f)
            continue;

        if (sead::Mathf::abs(source_pos.y - actor_pos.y) > 3.0f)
            continue;

        uking::ai::setBoneControlLookAtPos(actor, source_pos);

        // Do not avoid an explosive that sits between the actor and its target: the actor only
        // has to pass it if the target is on the other side of it.
        sead::Vector3f to_actor = actor_pos - source_pos;
        to_actor.normalize();
        sead::Vector3f to_target_from_source = *mTargetPos_d - source_pos;
        to_target_from_source.normalize();
        if (to_actor.dot(to_target_from_source) > 0.0f) {
            found_explosive = true;
            continue;
        }

        // Move sideways around the explosive: the offset is perpendicular to the direction to the
        // explosive and to the actor's up direction.
        sead::Vector3f dir_to_source = source_pos - actor_pos;
        dir_to_source.normalize();
        sead::Vector3f evade_dir = dir_to_source.cross(up_dir);
        evade_dir.normalize();

        // Pick the side the actor is facing away from; only the horizontal components matter.
        sead::Vector3f front = actor->getMtx().getBase(2);
        front.normalize();
        sead::Vector3f dir = source_pos - actor_pos;
        dir.normalize();
        if (front.x * dir.z - front.z * dir.x > 0.0f)
            evade_dir = -evade_dir;

        *offset = evade_dir * 5.0f;
        *offset *= *mSpeed_s;

        found_explosive = true;
        has_offset = true;
    }

    if (has_offset) {
        const f32 max_length = *mSpeed_s * 2.0f;
        if (offset->length() > max_length) {
            const f32 length = offset->length();
            if (length > 0.0f)
                *offset *= max_length / length;
        }
        *offset -= to_target * *mSpeed_s;
    }

    if (auto* mgr = actor->getDamageMgr()) {
        if (found_explosive) {
            if (!mDamageCallback.mDamageManager)
                mgr->addDamageCallback(4, &mDamageCallback);
        } else if (mDamageCallback.mDamageManager) {
            mgr->removeDamageCallback(&mDamageCallback);
        }
    }
}

}  // namespace uking::action
