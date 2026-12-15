#include "Game/Actor/AI/aiViewWaitEndWhenAimed.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

ViewWaitEndWhenAimed::ViewWaitEndWhenAimed(const InitArg& arg) : TimeredViewWait(arg) {}

ViewWaitEndWhenAimed::~ViewWaitEndWhenAimed() = default;

bool ViewWaitEndWhenAimed::init_(sead::Heap* heap) {
    if (!TimeredViewWait::init_(heap))
        return false;

    if (!mBoneName_s.isEmpty()) {
        if (auto* model = mActor->getModel()) {
            mBoneAccessKey.search(model, mBoneName_s);
            return true;
        }
    }

    mBoneAccessKey.getKey().reset();
    return true;
}

void ViewWaitEndWhenAimed::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredViewWait::enter_(params);
}

void ViewWaitEndWhenAimed::leave_() {
    TimeredViewWait::leave_();
}

void ViewWaitEndWhenAimed::calc_() {
    bool should_avoid = false;
    if (shouldAvoidTargetPlayerMaybe(&should_avoid, mActor, *mAimedAngle_s, *mBowRange_s,
                                     &mBoneAccessKey, true)) {
        const s32 end_time = *mEndTime_s;
        if (end_time <= 0) {
            setFinished();
            return;
        }

        const f32 max_time = static_cast<f32>(end_time);
        if (mRemainingTime >= max_time)
            mRemainingTime = max_time;
    }

    TimeredViewWait::calc_();
}

void ViewWaitEndWhenAimed::loadParams_() {
    TimeredViewWait::loadParams_();
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mAimedAngle_s, "AimedAngle");
    getStaticParam(&mBowRange_s, "BowRange");
    getStaticParam(&mBoneName_s, "BoneName");
}

}  // namespace uking::ai
