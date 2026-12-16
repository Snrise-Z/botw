#include "Game/Actor/AI/aiGiantStoneShootAngrySelect.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

GiantStoneShootAngrySelect::GiantStoneShootAngrySelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

GiantStoneShootAngrySelect::~GiantStoneShootAngrySelect() = default;

bool GiantStoneShootAngrySelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool GiantStoneShootAngrySelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool GiantStoneShootAngrySelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GiantStoneShootAngrySelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* handle = *mIgniteHandle_d;
    if (handle != nullptr && handle->isProcReady() &&
        (mWasAngry ||
         static_cast<s32>(sead::GlobalRandom::instance()->getU32(100)) >= *mThrowableAngryRate_s)) {
        changeToThrowStoneChild();
    } else {
        mWasAngry = true;
        changeChild("怒り", nullptr);
    }
}

void GiantStoneShootAngrySelect::calc_() {}

void GiantStoneShootAngrySelect::changeToThrowStoneChild() {
    mWasAngry = false;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addPointer(*mIgniteHandle_d, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
    changeChild("投石", &params);
}

void GiantStoneShootAngrySelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GiantStoneShootAngrySelect::loadParams_() {
    getStaticParam(&mThrowableAngryRate_s, "ThrowableAngryRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
}

}  // namespace uking::ai
