#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class ICalculateBlendWeightCallback;
class SkeletalAnimObj;
class SkeletonObj;

/// Blends the skeletal animations that were calculated for a model.
///
/// NOTE: the type lives in the nnware g3d library but its header is not part of the checked-out
/// revision; it is declared here until the library provides it.
class SkeletalAnimBlender {
public:
    /// Data required to set up a blender. CalculateMemorySize() fills in the memory requirements,
    /// and Initialize() is given a buffer of the resulting size.
    struct InitializeArgument {
        void CalculateMemorySize();

        s32 mBoneCount;  // 0x00
        u32 _04;         // 0x04
        u64 mSize;       // 0x08
        u64 mAlignment;  // 0x10
        u64 mOffset;     // 0x18
        u64 _20;         // 0x20
        u64 _28;         // 0x28
        u64 _30;         // 0x30
    };
    KSYS_CHECK_SIZE_NX150(InitializeArgument, 0x38);

    bool Initialize(const InitializeArgument& arg, void* buffer, size_t size);
    void ClearResult();
    void Blend(SkeletalAnimObj* animObj, f32 weight);
    void ApplyTo(SkeletonObj* skeleton) const;
    void SetCalculateBlendWeightCallback(ICalculateBlendWeightCallback* callback) {
        mCalculateBlendWeightCallback = callback;
    }

private:
    void* mBuffer;                       // 0x00
    u16 _08;                             // 0x08
    u16 mBoneCount;                      // 0x0a
    u32 mFlags;                          // 0x0c
    void* mBlendWeightBuffer = nullptr;  // 0x10
    ICalculateBlendWeightCallback* mCalculateBlendWeightCallback = nullptr;  // 0x18
};
KSYS_CHECK_SIZE_NX150(SkeletalAnimBlender, 0x20);

}  // namespace nn::g3d
