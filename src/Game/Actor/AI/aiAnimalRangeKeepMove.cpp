#include "Game/Actor/AI/aiAnimalRangeKeepMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

AnimalRangeKeepMove::AnimalRangeKeepMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalRangeKeepMove::~AnimalRangeKeepMove() = default;

bool AnimalRangeKeepMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline f32 AnimalRangeKeepMove::getTargetDistance() const {
    auto* actor = mActor;
    const sead::Vector3f* target_pos = getEnemyTargetPos(actor);
    const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
    const f32 dx = target_pos->x - actor_pos.x;
    const f32 dz = target_pos->z - actor_pos.z;
    return sead::Vector3f(dx, 0.0f, dz).length();
}

inline void AnimalRangeKeepMove::changeToApproach() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("接近", &pack);
}

inline void AnimalRangeKeepMove::changeToLeave() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("離脱", &pack);
}

inline void AnimalRangeKeepMove::changeToNormal() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("通常行動", &pack);
}

// NON_MATCHING: pure codegen difference. The horizontal distance subtraction holds the target's Z
// component in a different register; the emitted instructions and control flow are otherwise the
// same.
void AnimalRangeKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 min = sead::Mathi::min(*mBattleEndTimerMin_s, *mBattleEndTimerMax_s);
    const s32 max = sead::Mathi::max(*mBattleEndTimerMin_s, *mBattleEndTimerMax_s);
    mBattleEndTimerMin = min;
    mBattleEndTimerMax = max;
    mBattleEndTimer = max != min ?
                          static_cast<f32>(sead::GlobalRandom::instance()->getS32Range(min, max)) :
                          static_cast<f32>(min);

    mTargetPos = *getEnemyTargetPos(mActor);

    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle)) {
        changeToLeave();
        return;
    }

    if (getTargetDistance() > *mCloseStartDist_s) {
        changeToApproach();
        return;
    }

    if (getTargetDistance() < *mLeaveEndDist_s)
        changeToLeave();
    else
        changeToNormal();
}

// NON_MATCHING: pure codegen difference. The register allocator picks a different register for the
// target's Z component in every inlined horizontal distance computation, and at two call sites it
// keeps the actor pointer in a callee-saved register instead of reloading it. The control flow and
// behaviour are identical.
void AnimalRangeKeepMove::calc_() {
    auto* child = getCurrentChild();
    f32& timer = mBattleEndTimer;

    if (getTargetDistance() > *mBattleEndDist_s) {
        ksys::Timer::update(&timer, -1.0f);
    } else {
        const s32 min = mBattleEndTimerMin;
        const s32 max = mBattleEndTimerMax;
        timer = max != min ?
                    static_cast<f32>(sead::GlobalRandom::instance()->getS32Range(min, max)) :
                    static_cast<f32>(min);
    }

    if (timer <= 0.0f) {
        setFailed();
        return;
    }

    mTargetPos = *getEnemyTargetPos(mActor);
    child->setDynamicParam(mTargetPos, "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("旋回")) {
            changeToLeave();
        } else if (isCurrentChild("接近")) {
            changeToNormal();
        } else if (isCurrentChild("離脱")) {
            if (getTargetDistance() > *mCloseStartDist_s)
                changeToApproach();
            else
                changeToNormal();
        } else if (child->isFinished()) {
            setFinished();
        } else {
            changeToNormal();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("通常行動")) {
            if (timer <= 0.0f) {
                setFailed();
            } else {
                if (getTargetDistance() > *mCloseStartDist_s)
                    changeToApproach();
                else if (getTargetDistance() < *mLeaveStartDist_s)
                    changeToLeave();
            }
        } else if (isCurrentChild("接近")) {
            if (timer <= 0.0f) {
                setFailed();
            } else {
                if (getTargetDistance() < *mCloseEndDist_s)
                    changeToNormal();
            }
        } else if (isCurrentChild("離脱")) {
            if (getTargetDistance() > *mLeaveEndDist_s)
                changeToNormal();
        }
    }
}

void AnimalRangeKeepMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalRangeKeepMove::loadParams_() {
    getStaticParam(&mBattleEndTimerMin_s, "BattleEndTimerMin");
    getStaticParam(&mBattleEndTimerMax_s, "BattleEndTimerMax");
    getStaticParam(&mCloseStartDist_s, "CloseStartDist");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getStaticParam(&mLeaveStartDist_s, "LeaveStartDist");
    getStaticParam(&mLeaveEndDist_s, "LeaveEndDist");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
}

bool AnimalRangeKeepMove::isChangeable() const {
    return ksys::act::ai::Ai::isChangeable();
}

}  // namespace uking::ai
