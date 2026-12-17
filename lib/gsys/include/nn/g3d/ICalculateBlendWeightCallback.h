#pragma once

#include <basis/seadTypes.h>

namespace nn::g3d {

/// Interface that computes the blend weights of the bones of a partial skeletal animation.
/// gsys::ModelAnimation implements it; its virtual table stores the destructor and Exec() right
/// after the two destructors.
class ICalculateBlendWeightCallback {
public:
    /// Blend state of the bone that is currently being calculated. The callback looks up the
    /// bone's weight and folds it into @a mWeight.
    struct CallbackArg {
        s32 mBoneIndex;  // 0x00
        f32 mWeight;     // 0x04
    };

    virtual ~ICalculateBlendWeightCallback() = 0;
    /// Computes the blend weight of the bone that @a arg describes.
    virtual void Exec(CallbackArg& arg) = 0;
};

}  // namespace nn::g3d
