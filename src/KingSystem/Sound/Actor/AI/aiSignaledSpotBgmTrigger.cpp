#include "KingSystem/Sound/Actor/AI/aiSignaledSpotBgmTrigger.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/Actor/AI/aiSpotBgmTriggerParams.h"

namespace ksys::snd {

SignaledSpotBgmTrigger::SignaledSpotBgmTrigger(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SignaledSpotBgmTrigger::~SignaledSpotBgmTrigger() = default;

bool SignaledSpotBgmTrigger::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SignaledSpotBgmTrigger::enter_(act::ai::InlineParamPack*) {
    changeChild("待機", nullptr);
}

void SignaledSpotBgmTrigger::calc_() {
    const bool signal = getActor()->checkBasicSig();
    if (mBasicSig == signal)
        return;

    if (signal) {
        act::ai::InlineParamPack params;
        params.addInt(0, "SoundDelay", -1);
        addSpotBgmString(params, "Sound", mSound_m);
        addSpotBgmString(params, "SLinkInst", "SpotBgm");
        changeChild("再生", &params);
    } else {
        changeChild("待機", nullptr);
    }
    mBasicSig = signal;
}

void SignaledSpotBgmTrigger::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SignaledSpotBgmTrigger::loadParams_() {
    getMapUnitParam(&mIsStopWithoutReductionY_m, "IsStopWithoutReductionY");
    getMapUnitParam(&mSound_m, "Sound");
}

}  // namespace ksys::snd
