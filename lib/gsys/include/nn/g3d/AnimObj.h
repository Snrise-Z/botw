#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/AnimFrameCtrl.h"

namespace nn::g3d {

class ModelObj;
class ResModel;

/// Partial model of a g3d animation object. Only the members and the virtual table layout used by
/// gsys are declared.
class AnimObj {
public:
    /// How an animation binds to a model when only part of it is applied. The value is stored in
    /// two bits of the animation object's bind flags, so the game only uses the four modes below.
    enum BindFlag {
        BIND_FLAG_NONE = 0,
        BIND_FLAG_PARTIAL = 1,
        BIND_FLAG_ADD = 2,
        BIND_FLAG_ADD_PARTIAL = 3,
    };

    AnimObj();

    virtual ~AnimObj() = default;
    virtual void ClearResult();
    virtual void Calculate();
    virtual void Bind(const ResModel* res_model);
    virtual void Bind(const ModelObj* model_obj);
    virtual void BindFast(const ResModel* res_model);
    virtual void ApplyTo(ModelObj* model_obj) const;

    AnimFrameCtrl* mFrameCtrl;  // 0x08
    u8 _10[0x40];               // 0x10
    u8* mBuffer;                // 0x50
    u8 _58[0x10];               // 0x58
};
KSYS_CHECK_SIZE_NX150(AnimObj, 0x68);

}  // namespace nn::g3d
