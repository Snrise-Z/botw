#include "Game/Actor/Action/actionLastBossBlowOff.h"

namespace uking::action {

LastBossBlowOff::LastBossBlowOff(const InitArg& arg) : BlownOff(arg) {}

LastBossBlowOff::~LastBossBlowOff() = default;

bool LastBossBlowOff::init_(sead::Heap* heap) {
    return BlownOff::init_(heap);
}

void LastBossBlowOff::enter_(ksys::act::ai::InlineParamPack* params) {
    BlownOff::enter_(params);
    mTimer.reset(static_cast<f32>(*mTime_s));
}

void LastBossBlowOff::leave_() {
    BlownOff::leave_();
}

void LastBossBlowOff::loadParams_() {
    BlownOff::loadParams_();
}

s32 LastBossBlowOff::getTime() {
    return static_cast<s32>(mTimer.value);
}

bool LastBossBlowOff::shouldForceFinish() {
    return Ragdoll::shouldForceFinish();
}

void LastBossBlowOff::calc_() {
    BlownOff::calc_();
    mTimer.update();
}

}  // namespace uking::action
