#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/AnimFrameCtrl.h"
#include "nn/g3d/AnimObj.h"
#include "nn/g3d/AnimObjBufferInfo.h"

namespace sead {
class Heap;
}

namespace nn::g3d {

class ModelObj;
class ResBoneVisibilityAnim;
class ResModel;

/// Partial model of a g3d bone visibility animation object. Only the members used by gsys are
/// declared.
class BoneVisibilityAnimObj : public AnimObj {
public:
    BoneVisibilityAnimObj() = default;

    struct InitializeArgument {
        InitializeArgument();

        void CalculateMemorySize();

        /// A frame cache buffer is allocated by CalculateMemorySize() when both mEnableFrameCache
        /// and mUseFrameCache are set.
        s32 mModelBoneCount;            // 0x00
        s32 mBoneCount;                 // 0x04
        s32 mFrameCount;                // 0x08
        u8 mEnableFrameCache;           // 0x0c
        u8 mUseFrameCache;              // 0x0d
        u8 _0e[0x2];                    // 0x0e
        u64 mMemorySize;                // 0x10
        u64 mBufferAlignment;           // 0x18
        AnimObjBufferInfo mBuffers[3];  // 0x20
    };
    KSYS_CHECK_SIZE_NX150(InitializeArgument, 0x80);

    struct Builder : InitializeArgument {};

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t buffer_size);
    void SetResource(const ResBoneVisibilityAnim* res);

    void ClearResult() override;
    void Calculate() override;
    void Bind(const ResModel* res_model) override;
    void Bind(const ModelObj* model_obj) override;
    void BindFast(const ResModel* res_model) override;
    void ApplyTo(ModelObj* model_obj) const override;

    const ResBoneVisibilityAnim* mResAnim = nullptr;  // 0x68
    u8 _70[0x10];                                     // 0x70
};
KSYS_CHECK_SIZE_NX150(BoneVisibilityAnimObj, 0x80);

inline BoneVisibilityAnimObj::InitializeArgument::InitializeArgument()
    : mMemorySize(0), mBufferAlignment(0) {}

}  // namespace nn::g3d
