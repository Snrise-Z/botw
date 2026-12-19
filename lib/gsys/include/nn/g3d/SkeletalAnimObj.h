#pragma once

#include <basis/seadTypes.h>

#include <nn/g3d/detail/g3d_BufferInfo.h>
#include <nn/g3d/g3d_AnimFrameCtrl.h>
#include <nn/g3d/g3d_ModelAnimObj.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::g3d {

class ModelObj;
class ResModel;
class ResSkeleton;
class ResSkeletalAnim;

/// Partial model of a g3d skeletal animation object. Only the members used by gsys are declared.
class SkeletalAnimObj : public ModelAnimObj {
public:
    SkeletalAnimObj() = default;

    /// Data required to set up a skeletal animation object. CalculateMemorySize() computes the
    /// size of the internal buffers; the caller then provides a buffer of that size to
    /// Initialize().
    struct InitializeArgument {
        InitializeArgument();

        void CalculateMemorySize();

        /// A frame cache buffer is allocated by CalculateMemorySize() when both mEnableFrameCache
        /// and mUseFrameCache are set, and a per-bone buffer when mEnableBoneBuffer is set.
        s32 mModelBoneCount;              // 0x00
        s32 mBoneCount;                   // 0x04
        s32 mFrameCount;                  // 0x08
        u8 mEnableFrameCache;             // 0x0c
        u8 mUseFrameCache;                // 0x0d
        u8 mEnableBoneBuffer;             // 0x0e
        u8 _0f;                           // 0x0f
        u64 mMemorySize;                  // 0x10
        const ResSkeletalAnim* mResAnim;  // 0x18
        detail::BufferInfo mBuffers[4];   // 0x20
    };
    KSYS_CHECK_SIZE_NX150(InitializeArgument, 0xa0);

    /// Builder configured by the caller before the animation object is initialized.
    struct Builder : InitializeArgument {};

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t buffer_size);
    void SetResource(const ResSkeletalAnim* res);

    void ClearResult() override;
    void Calculate() override;
    void Bind(const ResModel* res_model) override;
    void Bind(const ModelObj* model_obj) override;
    void BindFast(const ResModel* res_model) override;
    void ApplyTo(ModelObj* model_obj) const override;

    /// Sets the bind flag of one bone and of every bone below it in the skeleton.
    void SetBindFlag(const ResSkeleton* res_skeleton, int bone_index, AnimObj::BindFlag bind_flag);

    const ResSkeletalAnim* mResAnim = nullptr;  // 0x68
    u8 _70[0x10];                               // 0x70
    void* mMatrixPalette = nullptr;             // 0x80
};
KSYS_CHECK_SIZE_NX150(SkeletalAnimObj, 0x88);

inline SkeletalAnimObj::InitializeArgument::InitializeArgument()
    : mMemorySize(0), mResAnim(nullptr) {}

}  // namespace nn::g3d
