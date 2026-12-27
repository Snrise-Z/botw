#include "Game/Actor/AI/aiTemperatureRandSelect.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

TemperatureRandSelect::TemperatureRandSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TemperatureRandSelect::~TemperatureRandSelect() = default;

bool TemperatureRandSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TemperatureRandSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto* chemical = mActor->getChemicalStuff();
    if (!chemical) {
        changeChild("行動Ａ", params);
        return;
    }

    const f32 delta = chemical->getTemperature() - *mBaseTemperature_s;
    f32 ratio = 0.0f;
    if (delta < 0.0f) {
        if (*museBaseRatioTiming_s == -1)
            ratio = *mBaseChangeRatio_s;
    } else if (delta > 0.0f) {
        if (*museBaseRatioTiming_s == 1)
            ratio = *mBaseChangeRatio_s;
    }
    ratio += delta * *mTemperatureChangeRatio_s;
    ratio = sead::Mathf::clamp(ratio, 0.0f, 100.0f);
    if (sead::GlobalRandom::instance()->getF32() * 100.0f < ratio)
        changeChild("行動Ａ", params);
    else
        changeChild("行動Ｂ", params);
}

void TemperatureRandSelect::calc_() {}

void TemperatureRandSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TemperatureRandSelect::loadParams_() {
    getStaticParam(&mBaseChangeRatio_s, "BaseChangeRatio");
    getStaticParam(&museBaseRatioTiming_s, "useBaseRatioTiming");
    getStaticParam(&mTemperatureChangeRatio_s, "TemperatureChangeRatio");
    getStaticParam(&mBaseTemperature_s, "BaseTemperature");
}

}  // namespace uking::ai
