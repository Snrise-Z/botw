#include "KingSystem/Graphics/gfxCameraViewMtxCalc.h"

namespace ksys::gfx {

CameraViewMtxCalc::CameraViewMtxCalc() = default;

CameraViewMtxCalc::~CameraViewMtxCalc() {
    mViewMtxs.freeBuffer();
}

}  // namespace ksys::gfx
