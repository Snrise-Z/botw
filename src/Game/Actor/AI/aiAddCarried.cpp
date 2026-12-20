#include "Game/Actor/AI/aiAddCarried.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

AddCarried::AddCarried(const InitArg& arg) : AddCarriedBase(arg) {}

AddCarried::~AddCarried() = default;

bool AddCarried::init_(sead::Heap* heap) {
    return AddCarriedBase::init_(heap);
}

void AddCarried::enter_(ksys::act::ai::InlineParamPack* params) {
    AddCarriedBase::enter_(params);
}

void AddCarried::leave_() {
    AddCarriedBase::leave_();
}

void AddCarried::loadParams_() {
    AddCarriedBase::loadParams_();
}

ksys::act::ModelBindInfo* AddCarried::getModelBindInfo() {
    return &mModelBindInfo;
}

void AddCarried::initModelBindInfo() {
    ksys::act::Actor* actor = getActor();
    mModelBindInfo.mBoneName = getCarriedBoneName(actor)->cstr();
    mModelBindInfo.mKey.getKey().reset();
    mModelBindInfo.mMtx = *getCarriedMtx(actor);
    mModelBindInfo.mBindType = 0;
}

void AddCarried::setModelBindOffsetMtx(const sead::Matrix34f& mtx) {
    mModelBindInfo.mMtx = mtx;
}

}  // namespace uking::ai
