#include "aal/AuxBusCtrl.h"

#include "aal/AuxBusRootFx.h"

namespace aal {

AuxBusCtrl::AuxBusCtrl() : mBusType(0), _28(0), mRootFx(nullptr) {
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

void AuxBusCtrl::setAuxBusDataCtrl(AuxBusDataCtrl* ctrl) {
    mRootFx->setAuxBusDataCtrl(ctrl);
}

}  // namespace aal
