#include "aal/AuxBusCtrl.h"

#include <basis/seadNew.h>

#include "aal/AuxBusRootFx.h"

namespace aal {

AuxBusCtrl::AuxBusCtrl() : mBusType(0), mManager(nullptr), mRootFx(nullptr) {
    mArray.setBuffer(4, mArrayBuffer);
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
    mBusType = static_cast<s32>(arg.mBusType);
    mRootFx = new (heap, 8) AuxBusRootFx(arg.mBusType, arg.mDeviceType);
    mManager = arg.mManager;
    setObjName(arg.mName);
    mRootFx->initialize(arg.mRootFxArg, this, heap);
}

void AuxBusCtrl::setAuxBusDataCtrl(AuxBusDataCtrl* ctrl) {
    mRootFx->setAuxBusDataCtrl(ctrl);
}

}  // namespace aal
