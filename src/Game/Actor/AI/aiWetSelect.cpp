#include "Game/Actor/AI/aiWetSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

WetSelect::WetSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WetSelect::~WetSelect() = default;

bool WetSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WetSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto* chemical = mActor->getChemicalStuff();
    const f32 wet_rate = chemical && !(chemical->mFlags & (1u << 24)) ? chemical->mScale : 0.0f;
    changeChild(!chemical || wet_rate < *mWetRateThreashold_s ? "乾燥" : "濡れ", params);
}

void WetSelect::calc_() {}

void WetSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WetSelect::loadParams_() {
    getStaticParam(&mWetRateThreashold_s, "WetRateThreashold");
}

}  // namespace uking::ai
