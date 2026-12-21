#include "Game/Actor/AI/aiMimicryResetCheck.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

MimicryResetCheck::MimicryResetCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MimicryResetCheck::~MimicryResetCheck() = default;

bool MimicryResetCheck::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool MimicryResetCheck::isFinished() const {
    return getCurrentChild()->isFinished();
}

void MimicryResetCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("行動", params);
}

void MimicryResetCheck::calc_() {
    if (*mIsStartResetMimicry_a && *mMimicryMaterial_a >= 0) {
        const f32 reset_target = 0.0f;
        const f32 reset_rate = *mResetRate_s;
        if (ksys::VFR::lerp(&mMimicMaterialRatio, reset_target, reset_rate, reset_rate,
                            reset_rate * 0.1f)) {
            *mIsStartResetMimicry_a = false;
            *mMimicryMaterial_a = -1;
            mMimicMaterialRatio = 1.0f;
        }

        applyMimicMaterialToModelAndWeapons(mActor, *mMimicryMaterial_a, mMimicMaterialRatio);
    }

    if (getCurrentChild()->isFinished())
        setFinished();
    else if (getCurrentChild()->isFailed())
        setFailed();
}

void MimicryResetCheck::leave_() {
    if (*mMimicryMaterial_a >= 0)
        applyMimicMaterialToModelAndWeapons(mActor, *mMimicryMaterial_a, 0.0f);
}

void MimicryResetCheck::loadParams_() {
    getStaticParam(&mResetRate_s, "ResetRate");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

}  // namespace uking::ai
