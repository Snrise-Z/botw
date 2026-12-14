#include "aal/AuxBusCtrl.h"

#include <basis/seadNew.h>

#include "aal/AuxBusRootFx.h"

namespace aal {

AuxBusCtrl::AuxBusCtrl() : mBusType(BusType::Main), mOwner(nullptr), mRootFx(nullptr) {
    mDataCtrlArray.setBuffer(4, mDataCtrlBuffer);
    mIsActive = false;
    _69 = false;
}

AuxBusCtrl::~AuxBusCtrl() {
    mRootFx->clearAuxBusDataCtrl();
    mIsActive = true;
    if (mRootFx) {
        delete mRootFx;
        mRootFx = nullptr;
    }
}

void AuxBusCtrl::initialize(const CreateArg& arg, sead::Heap* heap) {
    mBusType = arg.mBusType;
    mRootFx = new (heap, 8) AuxBusRootFx(arg.mBusType, arg.mDeviceType);
    mOwner = arg.mOwner;
    setObjName(arg.mName);
    mRootFx->initialize(arg.mFxArg, this, heap);
}

void AuxBusCtrl::setAuxBusDataCtrl(AuxBusDataCtrl* ctrl) {
    mRootFx->setAuxBusDataCtrl(ctrl);
}

}  // namespace aal
