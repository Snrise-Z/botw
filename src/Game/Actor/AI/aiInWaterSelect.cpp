#include "Game/Actor/AI/aiInWaterSelect.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

InWaterSelect::InWaterSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InWaterSelect::~InWaterSelect() = default;

bool InWaterSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool InWaterSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool InWaterSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InWaterSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    selectWaterStateChild(params);
}

void InWaterSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void InWaterSelect::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutWaterDepth_s, "OutWaterDepth");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
    getStaticParam(&mIsForceChange_s, "IsForceChange");
}

void InWaterSelect::calc_() {
    if (!*mIsCheckEveryFrame_s)
        return;

    if (getCurrentChild()->isChangeable() || *mIsForceChange_s)
        selectWaterStateChild(nullptr);
}

void InWaterSelect::selectWaterStateChild(ksys::act::ai::InlineParamPack* params) {
    if (isCurrentChild("水中")) {
        f32 depth;
        if (mActor->getInWater()) {
            const f32 y_w = mActor->getMtx().getTranslation().y;
            depth = mActor->getWaterSurfaceY() - y_w;
        } else {
            depth = 0.0f;
        }

        if (depth <= *mOutWaterDepth_s)
            changeChild("水上", params);
        return;
    }

    const bool is_on_water = isCurrentChild("水上");
    f32 depth;
    if (mActor->getInWater()) {
        const f32 y_w = mActor->getMtx().getTranslation().y;
        depth = mActor->getWaterSurfaceY() - y_w;
    } else {
        depth = 0.0f;
    }

    if (is_on_water) {
        if (depth > *mInWaterDepth_s)
            changeChild("水中", params);
        return;
    }

    if (depth > *mInWaterDepth_s)
        changeChild("水中", params);
    else
        changeChild("水上", params);
}

}  // namespace uking::ai
