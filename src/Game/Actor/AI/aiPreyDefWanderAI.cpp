#include "Game/Actor/AI/aiPreyDefWanderAI.h"

namespace uking::ai {

PreyDefWanderAI::PreyDefWanderAI(const InitArg& arg) : DefWanderAI(arg) {}

// NON_MATCHING: the compiler does not inline the trivial DefWanderAI destructor, so the complete
// and deleting object destructors make an extra tail call before reaching Ai::~Ai. The logic is
// identical.
PreyDefWanderAI::~PreyDefWanderAI() = default;

bool PreyDefWanderAI::init_(sead::Heap* heap) {
    return DefWanderAI::init_(heap);
}

void PreyDefWanderAI::enter_(ksys::act::ai::InlineParamPack* params) {
    DefWanderAI::enter_(params);
    mTimesStuck = 0;
}

void PreyDefWanderAI::leave_() {
    DefWanderAI::leave_();
}

void PreyDefWanderAI::loadParams_() {
    DefWanderAI::loadParams_();
    getStaticParam(&mTimesStuckLimit_s, "TimesStuckLimit");
    getStaticParam(&mFramesStuckLimit_s, "FramesStuckLimit");
    getAITreeVariable(&mFramesStuckOnTerrain_a, "FramesStuckOnTerrain");
    getAITreeVariable(&mIsStuckOnTerrain_a, "IsStuckOnTerrain");
}

void PreyDefWanderAI::calc_() {
    if (isCurrentChild("最後の手段") || isCurrentChild("地形嵌り")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            changeChild("待機");
        return;
    }

    if (isCurrentChild("移動")) {
        if (getCurrentChild()->isFinished()) {
            mTimesStuck = 0;
        } else if ((*mIsStuckOnTerrain_a && *mFramesStuckOnTerrain_a >= *mFramesStuckLimit_s) ||
                   getCurrentChild()->isFailed()) {
            *mIsStuckOnTerrain_a = false;
            *mFramesStuckOnTerrain_a = 0.0f;
            if (++mTimesStuck >= *mTimesStuckLimit_s)
                changeChild("最後の手段");
            else
                changeChild("地形嵌り");
            return;
        }
    }

    DefWanderAI::calc_();
}

}  // namespace uking::ai
