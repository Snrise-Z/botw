#include "Game/Actor/AI/aiAssassinBattleMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AssassinBattleMove::AssassinBattleMove(const InitArg& arg) : EnemyRangeKeepMove(arg) {}

AssassinBattleMove::~AssassinBattleMove() = default;

bool AssassinBattleMove::init_(sead::Heap* heap) {
    return EnemyRangeKeepMove::init_(heap);
}

// NON_MATCHING: the greater-or-equal test is emitted with an equivalent floating-point condition
// code.
void AssassinBattleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    const sead::Vector3f target_pos = *getEnemyTargetPos(actor);
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    const f32 dx = target_pos.x - actor_pos.x;
    const f32 dz = target_pos.z - actor_pos.z;
    const f32 dist_sq = dx * dx + dz * dz;
    const f32 warp_dist = *mWarpDist_s;

    if (dist_sq >= warp_dist * warp_dist) {
        EnemyRangeKeepMove::enter_(params);
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("転移", &pack);
}

// NON_MATCHING: register allocation differs from the original.
void AssassinBattleMove::calc_() {
    auto* child = getCurrentChild();
    if (isCurrentChild("転移")) {
        child->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
        if (child->isFinished() || child->isFailed())
            changeToBattleStandby();
        return;
    }

    if (child->isChangeable()) {
        const sead::Vector3f target_pos = *getEnemyTargetPos(mActor);
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const f32 dx = target_pos.x - actor_pos.x;
        const f32 dz = target_pos.z - actor_pos.z;
        const f32 dist_sq = dx * dx + dz * dz;
        const f32 warp_dist = *mWarpDist_s;

        if (dist_sq < warp_dist * warp_dist) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("転移", &pack);
            return;
        }
    }

    EnemyRangeKeepMove::calc_();
}

void AssassinBattleMove::leave_() {
    EnemyRangeKeepMove::leave_();
}

void AssassinBattleMove::loadParams_() {
    EnemyRangeKeepMove::loadParams_();
    getStaticParam(&mWarpDist_s, "WarpDist");
}

}  // namespace uking::ai
