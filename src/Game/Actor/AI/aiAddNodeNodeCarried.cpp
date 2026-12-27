#include "Game/Actor/AI/aiAddNodeNodeCarried.h"

#include <math/seadQuat.h>

namespace uking::ai {

AddNodeNodeCarried::AddNodeNodeCarried(const InitArg& arg) : AddCarriedBase(arg) {}

AddNodeNodeCarried::~AddNodeNodeCarried() = default;

bool AddNodeNodeCarried::init_(sead::Heap* heap) {
    return AddCarriedBase::init_(heap);
}

void AddNodeNodeCarried::enter_(ksys::act::ai::InlineParamPack* params) {
    AddCarriedBase::enter_(params);
}

void AddNodeNodeCarried::leave_() {
    AddCarriedBase::leave_();
}

void AddNodeNodeCarried::loadParams_() {
    AddCarriedBase::loadParams_();
    getStaticParam(&mMyNode_s, "MyNode");
    getStaticParam(&mNodeRotOffset_s, "NodeRotOffset");
}

act::BoneOffsetActorBind* AddNodeNodeCarried::getModelBindInfo() {
    return &mModelBindInfo;
}

void AddNodeNodeCarried::setModelBindOffsetMtx(const sead::Matrix34f& mtx) {
    auto axis = *mNodeRotOffset_s;
    const f32 angle = axis.normalize();
    sead::Quatf rotation;
    rotation.setAxisRadian(axis, angle);
    sead::Matrix34f offset;
    offset.fromQuat(rotation);
    mModelBindInfo.mOffsetMtx.setMul(mtx, offset);
}

bool AddNodeNodeCarried::shouldWaitForLiftOffset() const {
    return false;
}

}  // namespace uking::ai
