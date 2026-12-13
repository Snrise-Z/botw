#include "Game/Actor/AI/aiEnemyNotice.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyNotice::EnemyNotice(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    if (uking::act::isPosInMtxFrontConeHorizontal(*mTargetPos_d, getActor()->getMtx(),
                                                  *mTurnStartAngle_s)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("気づき", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("ターン", &pack);
    }
}

void EnemyNotice::calc_() {
    sead::Vector3f pos = *mTargetPos_d;
    addBoneControlBoneHeightToPos(pos, getActor());
    setBoneControlLookAtPos(getActor(), pos);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ターン")) {
            changeToChaseChild();
        } else if (isFailed()) {
            setFailed();
        } else {
            setFinished();
        }
    } else {
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    }
}

void EnemyNotice::changeToChaseChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("追跡", &pack);
}

void EnemyNotice::leave_() {
    clearBoneControlLookAt(getActor());
}

void EnemyNotice::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
}

bool EnemyNotice::isFailed() const {
    if (!isCurrentChild("追跡"))
        return false;
    return getCurrentChild()->isFailed();
}

bool EnemyNotice::isFinished() const {
    if (!isCurrentChild("追跡"))
        return false;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
