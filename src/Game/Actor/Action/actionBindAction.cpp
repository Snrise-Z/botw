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
    mModelBindInfo.getLink().acquire(getBindParentActor(), false);
    mModelBindInfo.resetKey(&mModelBindInfo.getLink());
    mModelBindInfo.mBoneName = mNodeName_d;
    mModelBindInfo._98 = -1;
    mModelBindInfo.mMtx.makeRT(*mRotOffset_d, *mTransOffset_d);
    mActor->setModelBindInfo(&mModelBindInfo);
}

void BindAction::clearModelBind() {
    mActor->clearModelBindInfo(&mModelBindInfo);
}

}  // namespace uking::action
