#include "KingSystem/Sound/Actor/AI/aiSpotBgmTrigger.h"

#include "KingSystem/Sound/Actor/AI/aiSpotBgmTriggerParams.h"

namespace ksys::snd {

SpotBgmTrigger::SpotBgmTrigger(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SpotBgmTrigger::~SpotBgmTrigger() = default;

bool SpotBgmTrigger::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SpotBgmTrigger::enter_(act::ai::InlineParamPack*) {
    act::ai::InlineParamPack params;
    params.addInt(0, "SoundDelay", -1);
    addSpotBgmString(params, "Sound", mSound_m);
    addSpotBgmString(params, "SLinkInst", "SpotBgm");
    changeChild("再生", &params);
}

// Unlike the signaled trigger, this AI selects its child only on entry.
void SpotBgmTrigger::calc_() {}

void SpotBgmTrigger::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SpotBgmTrigger::loadParams_() {
    getMapUnitParam(&mIsStopWithoutReductionY_m, "IsStopWithoutReductionY");
    getMapUnitParam(&mSound_m, "Sound");
}

}  // namespace ksys::snd
