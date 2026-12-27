#include "Game/Actor/Action/actionArmorBindNodeAction.h"
#include "Game/Actor/actArmorBase.h"

namespace uking::action {

ArmorBindNodeAction::ArmorBindNodeAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ArmorBindNodeAction::~ArmorBindNodeAction() = default;

void ArmorBindNodeAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ArmorBindNodeAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void ArmorBindNodeAction::loadParams_() {
    getDynamicParam(&mBoneName_d, "BoneName");
    getDynamicParam(&mPosOffset_d, "PosOffset");
    getDynamicParam(&mRotOffsetXyz_d, "RotOffsetXyz");
}

void ArmorBindNodeAction::calc_() {
    if (auto* bind = getModelBindInfo()) {
        const auto rotation = *mRotOffsetXyz_d;
        bind->mMtx.makeRT(rotation, *mPosOffset_d);
    }
}

ksys::act::ModelBindInfo* ArmorBindNodeAction::getModelBindInfo() {
    auto* actor = mActor;
    if (!sead::IsDerivedFrom<act::ArmorBase>(actor))
        return nullptr;
    return &static_cast<act::ArmorBase*>(actor)->mModelBindInfo;
}

}  // namespace uking::action
