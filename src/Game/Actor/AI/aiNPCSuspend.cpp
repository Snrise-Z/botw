#include "Game/Actor/AI/aiNPCSuspend.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

NPCSuspend::NPCSuspend(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCSuspend::~NPCSuspend() {
    ;
}

bool NPCSuspend::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCSuspend::enter_(ksys::act::ai::InlineParamPack* params) {
    mRetryCount = *mRetryCount_s;
    mWaitTimer.reset(*mWaitTime_s);
    changeChild("停止", nullptr);
}

void NPCSuspend::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference. The retry count's decrement is folded into a
// flags-setting subtraction and the branch tests the new value instead of comparing the old one;
// the two equal wait-timer values are stored separately instead of as a pair; the "ASName"
// parameter construction is scheduled after the cstr() call; and the cold setFailed block is placed
// inline rather than after the epilogue. The values, call sequence and control flow are identical.
void NPCSuspend::calc_() {
    if (isFinished())
        return;

    if (isCurrentChild("停止")) {
        mWaitTimer.update();
        if (mWaitTimer.value > sead::Mathf::epsilon())
            return;

        ksys::phys::NavMeshCharacter* nav_mesh = getActor()->getNavMeshCharacter();
        if (nav_mesh) {
            sead::Vector3f nearest;
            if (nav_mesh
                    ->queryNearestPosition(&nearest, getActor()->getMtx().getTranslation(),
                                           *mSearchRadius_s)
                    .isValid()) {
                if ((getActor()->getMtx().getTranslation() - nearest).length() < 0.5f) {
                    setFinished();
                    return;
                }

                mMoveTimer.reset(*mEndMoveTime_s);

                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(nearest, "TargetPos", -1);
                pack.addPointer(const_cast<char*>(mASName_d.cstr()), "ASName",
                                ksys::AIDefParamType::String, -1);
                changeChild("移動", &pack);
                return;
            }
        }

        mWaitTimer.reset(*mWaitTime_s);
        changeChild("停止", nullptr);
        return;
    }

    if (isCurrentChild("移動")) {
        if (getCurrentChild()->isFinished()) {
            setFinished();
            return;
        }

        mMoveTimer.update();
        if (mMoveTimer.value > sead::Mathf::epsilon())
            return;

        const s32 retry_count = mRetryCount;
        mRetryCount = retry_count - 1;
        if (retry_count < 2) {
            setFailed();
        } else {
            mWaitTimer.reset(*mWaitTime_s);
            changeChild("停止", nullptr);
        }
    }
}

void NPCSuspend::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mEndMoveTime_s, "EndMoveTime");
    getStaticParam(&mRetryCount_s, "RetryCount");
    getStaticParam(&mSearchRadius_s, "SearchRadius");
    getDynamicParam(&mASName_d, "ASName");
}

}  // namespace uking::ai
