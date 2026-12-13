#include "Game/Actor/Action/actionBindPlayerNodeBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BindPlayerNodeBase::BindPlayerNodeBase(const InitArg& arg) : ActionEx(arg) {}

void BindPlayerNodeBase::enter_(ksys::act::ai::InlineParamPack* params) {
    playOpenAS();
    mFlags.set(Flag::Changeable);

    mModelBindInfo.getLink() = act::PlayerInfo::getSomeProcLink();
    ksys::act::ActorBind& bind = mModelBindInfo;
    bind.resetKey(&bind.getLink());
    mModelBindInfo.mBoneName = mBoneName_s;
    mModelBindInfo.mKey.getKey().reset();
    const sead::Vector3f rot = *mRotOffsetXyz_s;
    mModelBindInfo.mMtx.makeRT(rot, *mPosOffset_s);
    mActor->setModelBindInfo(&mModelBindInfo);
}

void BindPlayerNodeBase::leave_() {
    mActor->clearModelBindInfo(&mModelBindInfo);
}

void BindPlayerNodeBase::loadParams_() {
    getStaticParam(&mBoneName_s, "BoneName");
    getStaticParam(&mPosOffset_s, "PosOffset");
    getStaticParam(&mRotOffsetXyz_s, "RotOffsetXyz");
}

void BindPlayerNodeBase::calc_() {
    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
