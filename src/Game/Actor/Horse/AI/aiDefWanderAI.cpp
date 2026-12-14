#include "Game/Actor/Horse/AI/aiDefWanderAI.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

DefWanderAI::DefWanderAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DefWanderAI::~DefWanderAI() = default;

bool DefWanderAI::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool DefWanderAI::isFinished() const {
    const s32 finish_change_count = *mFinishChangeCount_s;
    if (finish_change_count < 0)
        return false;
    return mChangeCount > finish_change_count;
}

inline void DefWanderAI::resetWaitTimer() {
    const f32 max_wait_time = *mMaxWaitTime_s;
    if (max_wait_time < 0.0f) {
        mTimer.value = -1.0f;
        mTimer.previous_value = -1.0f;
        mTimer.rate = 0.0f;
        return;
    }

    const f32 min_wait_time = *mMinWaitTime_s;
    const f32 range = sead::Mathf::clampMin(max_wait_time - min_wait_time, 0.0f);
    const f32 wait =
        sead::GlobalRandom::instance()->getF32Range(0.0f, range) + min_wait_time + 0.5f;
    mTimer.value = wait;
    mTimer.previous_value = wait;
    mTimer.rate = -1.0f;
}

void DefWanderAI::enter_(ksys::act::ai::InlineParamPack* params) {
    getActor()->getMtx().getTranslation(mBasePos);
    resetWaitTimer();
    changeChild("待機");
    mChangeCount = 0;
}

void DefWanderAI::changeToMove() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mBasePos, "BasePos", -1);
    pack.addVec3(mBasePos, "TargetPos", -1);
    changeChild("移動", &pack);
}

void DefWanderAI::changeToWaitOrMove() {
    const s32 count = mChangeCount++;
    const s32 finish_change_count = *mFinishChangeCount_s;
    if (finish_change_count >= 0 && count >= finish_change_count)
        return;

    f32 change_wait_rate = *mChangeWaitRate_s;
    if (isCurrentChild("待機"))
        change_wait_rate /= 5.0f;

    if (sead::GlobalRandom::instance()->getF32() < change_wait_rate) {
        resetWaitTimer();
        changeChild("待機");
    } else {
        changeToMove();
    }
}

void DefWanderAI::calc_() {
    mTimer.update();

    if (isCurrentChild("待機") && mTimer.hasEnded(0.0f)) {
        if (!*mCheckWaitIsChangable_s || getCurrentChild()->isChangeable())
            changeToWaitOrMove();
    }

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    auto* nav_mesh = getActor()->getNavMeshCharacter();
    const s32 is_prey_or_swarm = ksys::act::isPreyOrSwarm(getActor());
    if (nav_mesh && is_prey_or_swarm && (nav_mesh->getNavMeshInfo() & 0xffff) == 0x17) {
        resetWaitTimer();
        changeChild("待機");
        return;
    }

    if (isCurrentChild("移動") && getCurrentChild()->isFailed())
        changeToMove();
    else
        changeToWaitOrMove();
}

void DefWanderAI::loadParams_() {
    getStaticParam(&mFinishChangeCount_s, "FinishChangeCount");
    getStaticParam(&mChangeWaitRate_s, "ChangeWaitRate");
    getStaticParam(&mMaxWaitTime_s, "MaxWaitTime");
    getStaticParam(&mMinWaitTime_s, "MinWaitTime");
    getStaticParam(&mCheckWaitIsChangable_s, "CheckWaitIsChangable");
}

}  // namespace uking::ai
