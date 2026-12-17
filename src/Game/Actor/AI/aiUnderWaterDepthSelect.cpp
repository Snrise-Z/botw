#include "Game/Actor/AI/aiUnderWaterDepthSelect.h"

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

UnderWaterDepthSelect::UnderWaterDepthSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

UnderWaterDepthSelect::~UnderWaterDepthSelect() = default;

bool UnderWaterDepthSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the compiler batches two of the position's word stores into a pair and
// reorders one store; the copied positions are identical.
void UnderWaterDepthSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f deep_pos = pos;
    deep_pos.y -= *mDeepDepth_s;

    if (mActor->getInWater() &&
        !uking::act::rayCastSimple(pos, deep_pos, nullptr, nullptr, nullptr, 0.0f))
        changeChild("深瀬", params);
    else
        changeChild("浅瀬", params);
}

void UnderWaterDepthSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: the compiler keeps the deep/shallow flag in a register instead of
// materialising it, and places the position temporaries in different stack slots; the logic is
// identical.
void UnderWaterDepthSelect::calc_() {
    if (*mOnEnterOnly_s)
        return;

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f deep_pos = pos;
    deep_pos.y -= *mDeepDepth_s;

    const bool deep = mActor->getInWater() &&
                      !uking::act::rayCastSimple(deep_pos, pos, nullptr, nullptr, nullptr, 0.0f);

    if (*mForceDeepChange_s && deep && !isCurrentChild("深瀬")) {
        changeChild("深瀬");
        return;
    }

    if (!getCurrentChild()->isChangeable())
        return;

    if (deep) {
        if (!isCurrentChild("深瀬"))
            changeChild("深瀬");
    } else {
        if (!isCurrentChild("浅瀬"))
            changeChild("浅瀬");
    }
}

bool UnderWaterDepthSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool UnderWaterDepthSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool UnderWaterDepthSelect::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void UnderWaterDepthSelect::loadParams_() {
    getStaticParam(&mDeepDepth_s, "DeepDepth");
    getStaticParam(&mOnEnterOnly_s, "OnEnterOnly");
    getStaticParam(&mForceDeepChange_s, "ForceDeepChange");
}

}  // namespace uking::ai
