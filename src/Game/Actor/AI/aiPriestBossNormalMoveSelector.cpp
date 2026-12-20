#include "Game/Actor/AI/aiPriestBossNormalMoveSelector.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

PriestBossNormalMoveSelector::PriestBossNormalMoveSelector(const InitArg& arg) : PriestBoss(arg) {}

PriestBossNormalMoveSelector::~PriestBossNormalMoveSelector() = default;

bool PriestBossNormalMoveSelector::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

// NON_MATCHING: codegen only. The compiler keeps the two turn positions in registers until the
// shared tail instead of storing them inside both branches of the side check (which also leaves the
// stack frame 16 bytes smaller), hands the intermediate floating-point values of the horizontal
// directions and of the cross product out to different registers, and uses the commutative
// operands of the dot products in the opposite order. The branches taken, the values computed and
// the calls made are identical.
void PriestBossNormalMoveSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mMoveTargetPos_d, "MoveTargetPos", -1);

    if (!getPriestBossMetaAIUnit())
        return;

    const bool is_move_target_reachable = uking::act::checkNavMeshLineOfSightForCharacterMaybe(
        nullptr, getActor()->getNavMeshCharacter(), *mMoveTargetPos_d, 10.0f);

    mEntryIndex = getPriestBossMetaAIUnit()->findEntryIndexByActor(getActor());

    if (getPriestBossMetaAIUnit()->mPhase == 1 || getPriestBossMetaAIUnit()->mPhase == 3) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const sead::Vector3f player_pos = uking::act::getPlayerPosition();

        // Horizontal directions from the boss towards the player and towards the move target.
        sead::Vector3f player_dir(player_pos.x - actor_pos.x, 0.0f, player_pos.z - actor_pos.z);
        const f32 player_dist = player_dir.normalize();
        const sead::Vector3f target_pos = *mMoveTargetPos_d;
        sead::Vector3f target_dir(target_pos.x - actor_pos.x, 0.0f, target_pos.z - actor_pos.z);
        const f32 target_dist = target_dir.normalize();

        // Walk straight to the move target if the player is roughly in that direction and the
        // target is not behind the player, or if the target is right next to the boss.
        if (is_move_target_reachable &&
            ((player_dir.dot(target_dir) >= 0.45f && target_dist <= player_dist) ||
             target_dist <= 3.0f)) {
            changeChild("直進", &pack);
            return;
        }

        // Otherwise turn to the side of the move target, stepping to the left or to the right of
        // the boss depending on which side of it the target is on.
        sead::Vector3f turn_dir = player_dir.cross(sead::Vector3f::ey);
        turn_dir.normalize();

        sead::Vector3f turn_target_pos;
        sead::Vector3f turn_check_pos;
        if (target_dir.dot(turn_dir) > 0.0f) {
            turn_target_pos = actor_pos + turn_dir;
            turn_check_pos = actor_pos + turn_dir * 3.0f;
        } else {
            turn_target_pos = actor_pos - turn_dir;
            turn_check_pos = actor_pos - turn_dir * 3.0f;
        }

        pack.addVec3(turn_target_pos, "TargetPos", -1);
        if (uking::act::checkNavMeshLineOfSightForCharacterMaybe(
                nullptr, getActor()->getNavMeshCharacter(), turn_check_pos, 10.0f)) {
            changeChild("旋回", &pack);
        } else {
            setFailed();
        }
    } else if (is_move_target_reachable) {
        changeChild("直進", &pack);
    } else {
        setFailed();
    }
}

void PriestBossNormalMoveSelector::calc_() {
    PriestBoss::calc_();
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        setFinished();
}

void PriestBossNormalMoveSelector::leave_() {
    PriestBoss::leave_();
}

void PriestBossNormalMoveSelector::loadParams_() {
    PriestBoss::loadParams_();
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
}

}  // namespace uking::ai
