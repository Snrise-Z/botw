#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/AnimObj.h"

namespace nn::g3d {

/// Partial model of a g3d animation object that animates a model object. Only the parts used by
/// gsys are declared.
class ModelAnimObj : public AnimObj {
public:
    /// Sets the bind flag that controls how one bone of the animation is applied.
    void SetBindFlagImpl(int bone_index, AnimObj::BindFlag bind_flag);
};

KSYS_CHECK_SIZE_NX150(ModelAnimObj, 0x68);

}  // namespace nn::g3d
