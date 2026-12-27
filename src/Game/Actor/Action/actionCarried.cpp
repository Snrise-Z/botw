#include "Game/Actor/Action/actionCarried.h"

namespace uking::action {

Carried::Carried(const InitArg& arg) : ksys::act::ai::Action(arg), mConstraint(getActor()) {}

Carried::~Carried() {
    mConstraint.destroyConstraint();
}

bool Carried::hasUpdateForPreDeleteCb() {
    return true;
}

bool Carried::updateForPreDelete() {
    return mConstraint.isReadyForPreDelete();
}

bool Carried::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void Carried::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void Carried::leave_() {
    ksys::act::ai::Action::leave_();
}

void Carried::loadParams_() {
    getStaticParam(&mBindType_s, "BindType");
    getStaticParam(&mFailDistance_s, "FailDistance");
    getStaticParam(&mIsCreateItem_s, "IsCreateItem");
    getStaticParam(&mIsRecoverCharCtrlAxis_s, "IsRecoverCharCtrlAxis");
    getStaticParam(&mIsUseConstraint_s, "IsUseConstraint");
    getStaticParam(&mIsOnBaseLink_s, "IsOnBaseLink");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mHoldOnXLinkKey_s, "HoldOnXLinkKey");
}

void Carried::calc_() {
    ksys::act::ai::Action::calc_();
}

ksys::act::ModelBindInfo* Carried::getModelBindInfo() {
    return &mModelBindInfo;
}

void Carried::setBindMtx(const sead::Matrix34f& mtx) {
    mModelBindInfo.mMtx = mtx;
}

bool Carried::waitsForLiftOffsetBeforeHold() const {
    return true;
}

}  // namespace uking::action
