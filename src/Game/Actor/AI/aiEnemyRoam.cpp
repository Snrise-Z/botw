#include "Game/Actor/AI/aiEnemyRoam.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

EnemyRoam::EnemyRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
    mWalkFailed = false;
    changeChild("徘徊待機");
}

// NON_MATCHING: the navmesh type's low 16 bits are read more narrowly than in the original, and
// the roam position local is assigned a different stack slot. Both differences are codegen-only.
void EnemyRoam::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (isCurrentChild("徘徊歩行")) {
        if (getCurrentChild()->isFailed())
            mWalkFailed = true;
    } else if (isCurrentChild("徘徊待機")) {
        if (*mSearchPer_s > static_cast<s32>(sead::GlobalRandom::instance()->getU32(100))) {
            changeToWanderSearchChild();
            return;
        }

        if (ksys::phys::NavMeshCharacter* nav_mesh = getActor()->m45()) {
            if ((nav_mesh->getNavMeshType() & 0xffff) != 0x17) {
                sead::Vector3f target_pos;
                if (calcRoamPos(&target_pos)) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(target_pos, "TargetPos", -1);
                    changeChild("徘徊歩行", &pack);
                    return;
                }
            }
        }
    } else {
        if (ksys::phys::NavMeshCharacter* nav_mesh = getActor()->m45()) {
            if ((nav_mesh->getNavMeshType() & 0xffff) != 0x17) {
                sead::Vector3f target_pos;
                if (calcRoamPos(&target_pos)) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(target_pos, "TargetPos", -1);
                    changeChild("徘徊歩行", &pack);
                    return;
                }
            }
        }
    }

    changeChild("徘徊待機");
}

// NON_MATCHING: the multiply/add that builds the target position is scheduled differently.
void EnemyRoam::changeToWanderSearchChild() {
    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f target_pos;
    target_pos.setScaleAdd(3.0f, getActor()->getMtx().getBase(2),
                           getActor()->getMtx().getTranslation());
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("徘徊探索", &pack);
}

void EnemyRoam::loadParams_() {
    getStaticParam(&mSearchPer_s, "SearchPer");
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRnd_s, "TerritoryRadiusRnd");
    getStaticParam(&mMinMoveDist_s, "MinMoveDist");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

}  // namespace uking::ai
