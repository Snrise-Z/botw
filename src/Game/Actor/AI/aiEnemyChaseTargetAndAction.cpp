#include "Game/Actor/AI/aiEnemyChaseTargetAndAction.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyChaseTargetAndAction::EnemyChaseTargetAndAction(const InitArg& arg) : NavMove(arg) {
    mTimer = {};
    mTimer.rate = -1.0f;
}

EnemyChaseTargetAndAction::~EnemyChaseTargetAndAction() = default;

void EnemyChaseTargetAndAction::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMove::enter_(params);
    searchTargetPos();
}

void EnemyChaseTargetAndAction::leave_() {
    NavMove::leave_();
    clearBoneControlLookAt(mActor);
}

void EnemyChaseTargetAndAction::calc_() {
    NavMove::calc_();

    if (isCurrentChildGoStraightOrMove()) {
        sead::Vector3f pos;
        ksys::act::ActorLinkConstDataAccess accessor;
        if (mTargetActor_d->hasProc()) {
            ksys::act::acquireActor(mTargetActor_d, &accessor);
            accessor.getActorMtx().getTranslation(pos);
        } else {
            pos = *getEnemyTargetPos(mActor);
        }
        setBoneControlLookAtPos(mActor, pos);
    } else {
        clearBoneControlLookAt(mActor);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("アクション")) {
            if (getCurrentChild()->isFinished())
                setFinished();
            else
                setFailed();
        }
    }
}

// NON_MATCHING: codegen only - sead::ObjList's out-of-line copy routine (0x710038520c) is not
// declared in our sead headers yet, so the equivalent copy is written inline here; the resulting
// list contents are identical.
void EnemyChaseTargetAndAction::searchTargetPos() {
    if (isCatchTargetUncatchable(mTargetActor_d, *mLostDist_s, *mLostSpeed_s, *mLostAng_s, mActor))
        setFailed();

    mTimer.reset(*mRepathTime_s);

    ksys::act::ActorLinkConstDataAccess accessor;
    sead::Vector3f pos;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    accessor.getActorMtx().getTranslation(pos);

    if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &pos, nullptr, -1)) {
        if (isCurrentChildGoStraight())
            getCurrentChild()->setDynamicParam(pos, "TargetPos");
        else
            NavMove::changeToMoveToTargetPos(pos);
        return;
    }

    if (!isCurrentChildGoStraightOrMove())
        NavMove::changeToLookAround();

    NavMove::TargetPosList candidates;
    candidates.emplaceBack(pos);
    NavMove::TargetPosList list;
    for (auto it = candidates.begin(); it != candidates.end(); ++it)
        list.emplaceBack(*it);
    requestPathToCandidates(list);
}

void EnemyChaseTargetAndAction::updateTarget() {
    if (isCatchTargetUncatchable(mTargetActor_d, *mLostDist_s, *mLostSpeed_s, *mLostAng_s,
                                 mActor)) {
        setFailed();
        return;
    }

    if (isTargetWithinReach()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(*mTargetActor_d, "TargetActor", -1);
        changeChild("アクション", &pack);
        return;
    }

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        searchTargetPos();
}

bool EnemyChaseTargetAndAction::isTargetWithinReach() {
    if (isCatchTargetUncatchable(mTargetActor_d, *mLostDist_s, *mLostSpeed_s, *mLostAng_s, mActor))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    if ((target_pos - actor_pos).length() <= getReachDist())
        return true;
    return uking::act::hasBodyHitFromLink(mActor, mTargetActor_d);
}

void EnemyChaseTargetAndAction::onMoveFinished() {
    if (isCatchTargetUncatchable(mTargetActor_d, *mLostDist_s, *mLostSpeed_s, *mLostAng_s,
                                 mActor)) {
        setFailed();
        return;
    }

    if (isTargetWithinReach()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(*mTargetActor_d, "TargetActor", -1);
        changeChild("アクション", &pack);
        return;
    }

    searchTargetPos();
}

bool EnemyChaseTargetAndAction::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void EnemyChaseTargetAndAction::loadParams_() {
    NavMove::loadParams_();
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mLostDist_s, "LostDist");
    getStaticParam(&mLostSpeed_s, "LostSpeed");
    getStaticParam(&mLostAng_s, "LostAng");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
