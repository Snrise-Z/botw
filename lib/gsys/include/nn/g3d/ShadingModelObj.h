#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ResShadingModel;

/// Partial model of the runtime shading model of a material. The object is laid out inside a
/// buffer by Initialize(); only the back reference to the shading model resource is named here.
class ShadingModelObj {
public:
    /// The shading model resource the object was initialized from.
    const ResShadingModel* getResShadingModel() const { return mResShadingModel; }

private:
    const ResShadingModel* mResShadingModel;  // 0x00
    u8 _08[0x88 - 0x08];                      // 0x08
};
KSYS_CHECK_SIZE_NX150(ShadingModelObj, 0x88);

}  // namespace nn::g3d
