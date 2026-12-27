#include "Game/Actor/AI/aiOnEnterEventModeSelect.h"

#include "Game/Actor/actArmorBase.h"

namespace uking::ai {

OnEnterEventModeSelect::OnEnterEventModeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OnEnterEventModeSelect::~OnEnterEventModeSelect() = default;

bool OnEnterEventModeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void OnEnterEventModeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (act::isEventActive())
        changeChild("デモ中", params);
    else
        changeChild("非デモ中", params);
}

void OnEnterEventModeSelect::calc_() {}

void OnEnterEventModeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void OnEnterEventModeSelect::loadParams_() {}

}  // namespace uking::ai
