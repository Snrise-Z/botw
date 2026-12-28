#include "Game/Actor/Action/actionForkGelDisableBodyRot.h"
#include "Game/Actor/actGelEnemy.h"

namespace uking::action {

ForkGelDisableBodyRot::ForkGelDisableBodyRot(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkGelDisableBodyRot::~ForkGelDisableBodyRot() = default;

bool ForkGelDisableBodyRot::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkGelDisableBodyRot::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    if (auto* gel = sead::DynamicCast<act::GelEnemy>(mActor))
        gel->mFlags.set(act::GelEnemy::Flag::DisableBodyRoll);
}

void ForkGelDisableBodyRot::leave_() {
    if (auto* gel = sead::DynamicCast<act::GelEnemy>(mActor))
        gel->mFlags.reset(act::GelEnemy::Flag::DisableBodyRoll);
}

void ForkGelDisableBodyRot::loadParams_() {}

void ForkGelDisableBodyRot::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
