#include "Game/Actor/Action/actionBindAction.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BindAction::BindAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void BindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    playBindAS();
    bindToParent();
}

void BindAction::leave_() {
    clearModelBind();
}

void BindAction::loadParams_() {
    if (!mActor->getParam())
        return;

    getDynamicParam(&mNodeName_d, "NodeName");
    getDynamicParam(&mRotOffset_d, "RotOffset");
    getDynamicParam(&mTransOffset_d, "TransOffset");
}

void BindAction::calc_() {
    mModelBindInfo.mMtx.makeRT(*mRotOffset_d * 0.017453292f, *mTransOffset_d);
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
