#include "Game/Actor/AI/aiPreSleepCheck.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

PreSleepCheck::PreSleepCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PreSleepCheck::~PreSleepCheck() = default;

bool PreSleepCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler emits the two factors of the CheckDist
// multiplication in the opposite order (float multiplication is commutative); the values and all
// other instructions are identical.
void PreSleepCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Matrix34f& mtx = getActor()->getMtx();
    const sead::Vector3f fwd(mtx(0, 2), mtx(1, 2), mtx(2, 2));

    sead::Vector3f dir = -fwd;
    sead::Vector3f pos;
    mtx.getTranslation(pos);

    if (uking::act::navMeshCanReachTargetWithinAgentRadiusMaybe(
            getActor(), pos, pos - fwd * *mCheckDist_s, nullptr, -1)) {
        changeChild("睡眠", nullptr);
        return;
    }

    for (s32 i = 1; i <= 15; ++i) {
        dir = -fwd;
        sead::rotateY(&dir, i * (sead::Mathf::pi() / 16));
        if (uking::act::navMeshCanReachTargetWithinAgentRadiusMaybe(
                getActor(), pos, pos + dir * *mCheckDist_s, nullptr, -1)) {
            sead::Vector3f target = pos;
            target -= dir;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target, "TargetPos", -1);
            changeChild("回転", &pack);
            return;
        }

        dir = -fwd;
        sead::rotateY(&dir, -i * (sead::Mathf::pi() / 16));
        if (uking::act::navMeshCanReachTargetWithinAgentRadiusMaybe(
                getActor(), pos, pos + dir * *mCheckDist_s, nullptr, -1)) {
            sead::Vector3f target = pos;
            target -= dir;
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target, "TargetPos", -1);
            changeChild("回転", &pack);
            return;
        }
    }

    changeChild("睡眠", nullptr);
}

void PreSleepCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PreSleepCheck::loadParams_() {
    getStaticParam(&mCheckDist_s, "CheckDist");
    getStaticParam(&mCheckRadius_s, "CheckRadius");
}

void PreSleepCheck::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回転"))
            changeChild("睡眠");
    }
}

bool PreSleepCheck::isFailed() const {
    if (!isCurrentChild("睡眠"))
        return false;
    return getCurrentChild()->isFailed();
}

bool PreSleepCheck::isFinished() const {
    if (!isCurrentChild("睡眠"))
        return false;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
