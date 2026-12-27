#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "gsys/gsysModelAccessKey.h"

namespace sead {
class Heap;
template <s32>
class LongBitFlag;
}  // namespace sead

namespace nn::g3d {
class ResSkeleton;
class SkeletalAnimObj;
}  // namespace nn::g3d

namespace gsys {

class Model;

/// Base of a partial skeletal animation: an animation that is applied to only a subset of a
/// model's bones. The bind flags and the bone keys are filled in by the concrete subclass.
class PartialSkeletalAnmBase {
public:
    PartialSkeletalAnmBase() = default;
    virtual ~PartialSkeletalAnmBase() { mBindFlags.freeBuffer(); }

    virtual void initializeImpl_(s32 num, sead::Heap* heap) = 0;
    virtual BoneAccessKey& getBoneAccessKeyImpl_(s32 index) = 0;
    virtual const BoneAccessKey& getBoneAccessKeyImpl_(s32 index) const = 0;

    void initialize(s32 num, sead::Heap* heap);
    void resetBindFlags() { mBindFlagIndex = 0; }
    void apply(s32 index, const nn::g3d::ResSkeleton* skeleton,
               nn::g3d::SkeletalAnimObj* obj) const;
    void enumratePartialResultBone(Model* model,
                                   sead::Buffer<sead::LongBitFlag<1024>>* flags) const;

protected:
    u16 mBindFlagIndex = 0;  // 0x08
    /// Set while the bind flags below are waiting to be applied to the animation object; cleared
    /// by apply().
    mutable u16 mStateFlags = 1;  // 0x0a
    sead::Buffer<s8> mBindFlags;  // 0x10
};

}  // namespace gsys
