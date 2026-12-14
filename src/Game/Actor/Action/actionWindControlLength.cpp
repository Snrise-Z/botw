#include "Game/Actor/Action/actionWindControlLength.h"

#include <math/seadMathCalcCommon.h>

namespace uking::action {

WindControlLength::WindControlLength(const InitArg& arg) : WindControl(arg) {}

WindControlLength::~WindControlLength() = default;

bool WindControlLength::init_(sead::Heap* heap) {
    return WindControl::init_(heap);
}

void WindControlLength::enter_(ksys::act::ai::InlineParamPack* params) {
    WindControl::enter_(params);
}

void WindControlLength::leave_() {
    WindControl::leave_();
}

void WindControlLength::loadParams_() {
    WindControl::loadParams_();
    getMapUnitParam(&mWindLength_m, "WindLength");
}

void WindControlLength::calc_() {
    WindControl::calc_();
}

f32 WindControlLength::limitWindLength(f32 length) const {
    return sead::Mathf::clampMax(2.0f * *mWindLength_m, length);
}

}  // namespace uking::action
