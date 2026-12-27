#include "Game/Actor/AI/behaviorGelDisableEyeControl.h"

#include "Game/Actor/actGelEnemy.h"

namespace uking::behavior {

GelDisableEyeControl::GelDisableEyeControl(const InitArg& arg) : Behavior(arg) {}

GelDisableEyeControl::~GelDisableEyeControl() = default;

bool GelDisableEyeControl::init_(sead::Heap* heap) {
    return true;
}

void GelDisableEyeControl::enter() {
    if (auto* gel = sead::DynamicCast<act::GelEnemy>(mActor))
        gel->disableEyeControl(*mIsImmediate);
}

void GelDisableEyeControl::calc() {}

void GelDisableEyeControl::leave() {
    if (auto* gel = sead::DynamicCast<act::GelEnemy>(mActor))
        gel->mFlags.reset(act::GelEnemy::Flag::DisableEyeControl);
}

void GelDisableEyeControl::loadParams() {
    getBool(&mIsImmediate, "IsImmediate");
}

}  // namespace uking::behavior
