#include "Game/Actor/Action/actionBindAction.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BindAction::BindAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void BindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void BindAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void BindAction::loadParams_() {}

void BindAction::calc_() {
    ksys::act::ai::Action::calc_();
}

void BindAction::bindToParent() {
    ksys::act::ActorBind& bind = mModelBindInfo;
    bind.getLink().acquire(getBindParentActor(), false);
    bind.resetKey(&bind.getLink());
    mModelBindInfo.mBoneName = mNodeName_d->cstr();
    mModelBindInfo.mKey.getKey().reset();
    mModelBindInfo.mMtx.makeRT(*mRotOffset_d * 0.017453292f, *mTransOffset_d);
    mActor->setModelBindInfo(&mModelBindInfo);
}

void BindAction::clearModelBind() {
    mActor->clearModelBindInfo(&mModelBindInfo);
}

}  // namespace uking::action
