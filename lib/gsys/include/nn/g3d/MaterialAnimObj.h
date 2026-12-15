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
class ResMaterialAnim;
class ResModel;

/// Partial model of a g3d material animation object. Only the members used by gsys are declared.
class MaterialAnimObj : public AnimObj {
public:
    MaterialAnimObj() = default;

    struct InitializeArgument {
        InitializeArgument();

        void CalculateMemorySize();

        /// A frame cache buffer is allocated by CalculateMemorySize() when both mEnableFrameCache
        /// and mUseFrameCache are set.
        s32 mMaterialCount;             // 0x00
        s32 mAnimCount;                 // 0x04
        s32 mNodeCount;                 // 0x08
        s32 mTextureCount;              // 0x0c
        s32 mFrameCount;                // 0x10
        u8 mEnableFrameCache;           // 0x14
        u8 mUseFrameCache;              // 0x15
        u8 _16[0x2];                    // 0x16
        u64 mMemorySize;                // 0x18
        u64 mBufferAlignment;           // 0x20
        AnimObjBufferInfo mBuffers[6];  // 0x28
    };
    KSYS_CHECK_SIZE_NX150(InitializeArgument, 0xe8);

    struct Builder : InitializeArgument {};

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t buffer_size);
    void SetResource(const ResMaterialAnim* res);

    void ClearResult() override;
    void Calculate() override;
    void Bind(const ResModel* res_model) override;
    void Bind(const ModelObj* model_obj) override;
    void BindFast(const ResModel* res_model) override;
    void ApplyTo(ModelObj* model_obj) const override;

    const ResMaterialAnim* mResAnim = nullptr;  // 0x68
    u8 _70[0x30];                               // 0x70
};
KSYS_CHECK_SIZE_NX150(MaterialAnimObj, 0xa0);

inline MaterialAnimObj::InitializeArgument::InitializeArgument()
    : mMemorySize(0), mBufferAlignment(8) {}

}  // namespace nn::g3d
