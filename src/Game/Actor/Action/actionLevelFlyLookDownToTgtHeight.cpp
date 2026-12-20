#include "Game/Actor/Action/actionLevelFlyLookDownToTgtHeight.h"

namespace uking::action {

LevelFlyLookDownToTgtHeight::LevelFlyLookDownToTgtHeight(const InitArg& arg) : LevelFlyLook(arg) {}

LevelFlyLookDownToTgtHeight::~LevelFlyLookDownToTgtHeight() = default;

bool LevelFlyLookDownToTgtHeight::init_(sead::Heap* heap) {
    return LevelFlyLook::init_(heap);
}

void LevelFlyLookDownToTgtHeight::enter_(ksys::act::ai::InlineParamPack* params) {
    LevelFlyLook::enter_(params);
}

void LevelFlyLookDownToTgtHeight::leave_() {
    LevelFlyLook::leave_();
}

void LevelFlyLookDownToTgtHeight::loadParams_() {
    LevelFlyLook::loadParams_();
}

void LevelFlyLookDownToTgtHeight::calc_() {
    LevelFlyLook::calc_();
}

f32 LevelFlyLookDownToTgtHeight::getTargetHeight() {
    return mTargetPos_d->y - *mHeight_s;
}

bool LevelFlyLookDownToTgtHeight::isTargetHeightReached(f32 height) {
    return getTargetHeight() >= height;
}

}  // namespace uking::action
