#pragma once

#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Calculates the view matrices for the cameras that the renderer uses.
class CameraViewMtxCalc : public sead::hostio::Node {
public:
    CameraViewMtxCalc();
    virtual ~CameraViewMtxCalc();

    /// The view matrices and correction vectors for one camera.
    struct ViewMtx {
        sead::Matrix34f mMatrix0;  // 0x00
        sead::Matrix34f mMatrix1;  // 0x30
        sead::Vector3f mVector0;   // 0x60
        sead::Vector3f mVector1;   // 0x6c
    };
    KSYS_CHECK_SIZE_NX150(ViewMtx, 0x78);

private:
    sead::Buffer<ViewMtx> mViewMtxs;  // 0x08
    u16 mFlags = 0;                   // 0x18
    f32 mScale = 0.1f;                // 0x1c
};
KSYS_CHECK_SIZE_NX150(CameraViewMtxCalc, 0x20);

}  // namespace ksys::gfx
