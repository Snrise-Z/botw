#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ResMaterial;

/// The runtime material object of a g3d model. The SDK does not provide the class definition yet,
/// so the layout is reconstructed from the functions that use it.
class MaterialObj {
public:
    const ResMaterial* mResMaterial;  // 0x00
    u8 _08[0x78];                     // 0x08
};
KSYS_CHECK_SIZE_NX150(MaterialObj, 0x80);

}  // namespace nn::g3d
