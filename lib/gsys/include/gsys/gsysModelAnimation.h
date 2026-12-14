#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadBitUtil.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysG3dResAnimationEx.h"
#include "nn/g3d/AnimObj.h"
#include "nn/g3d/SkeletalAnimObj.h"

namespace gsys {

class ModelResource;
class PartialSkeletalAnmBase;

enum class SkeletalAnmType {
    Default = 0,
};

/// A reference to one animation of a model resource, made up of the animation type and an index
/// within that type.
template <typename T>
class AnimationAccessKey {
public:
    AnimationAccessKey() : mType(0), mIndex(0) {}
    AnimationAccessKey(T type) : mType(static_cast<s16>(type)), mIndex(0) {}

    bool isValid() const {
        const u32 key = sead::BitUtil::bitCastPtr<u32>(this);
        return key <= 0xfffeffff && (~key & 0xffff) != 0;
    }

private:
    s16 mType;   // 0x00
    s16 mIndex;  // 0x02
};

/// The runtime data of one skeletal animation.
class SkeletalAnm {
public:
    u8 _00[0x10];     // 0x00
    void* mResource;  // 0x10
    u8 _18[0x8];      // 0x18
    u8 mFlags;        // 0x20
    u8 _21[0x7];      // 0x21
};
KSYS_CHECK_SIZE_NX150(SkeletalAnm, 0x28);

/// A slot in which a skeletal animation can be played.
class SkeletalAnmSlot {
public:
    AnimationAccessKey<SkeletalAnmType> mKey;  // 0x00
    ModelResource* mResource;                  // 0x08
    u8 _10[0x8];                               // 0x10
    nn::g3d::SkeletalAnimObj mAnimObj;         // 0x18
};
KSYS_CHECK_SIZE_NX150(SkeletalAnmSlot, 0xa8);

/// A slot in which a material animation can be played.
class MaterialAnmSlot {
public:
    AnimationAccessKey<MaterialAnmType> mKey;  // 0x00
    u8 _04[0xc];                               // 0x04
    nn::g3d::AnimObj* mAnimObj;                // 0x10
    u8 _18[0x18];                              // 0x18
};
KSYS_CHECK_SIZE_NX150(MaterialAnmSlot, 0x30);

class ModelAnimation {
public:
    struct CreateArg {
        CreateArg();

        u32 mSkeletalAnimNum;  // 0x0
        u32 mMaterialAnimNum;  // 0x4
        u64 _8;                // 0x8
    };

    /// Returns the number of skeletal animations held by the model resource.
    s32 getSkeletalAnmNum() const { return mSkeletalAnms.size(); }

    s32 getMaterialAnmNum(MaterialAnmType type) const;
    void setSkeletalAnmByKey(s32 index, AnimationAccessKey<SkeletalAnmType> key,
                             const PartialSkeletalAnmBase* partial);
    void setMaterialAnmByKey(s32 index, AnimationAccessKey<MaterialAnmType> key, f32 frame);
    void setMaterialAnmFrame(s32 index, f32 frame);

    sead::Buffer<SkeletalAnmSlot>& getSkeletalAnmSlots() { return mSkeletalAnmSlots; }
    sead::Buffer<MaterialAnmSlot>& getMaterialAnmSlots() { return mMaterialAnmSlots; }

private:
    u8 _00[0x10];                                     // 0x00
    sead::Buffer<void*> _10;                          // 0x10
    u8 _20[0x20];                                     // 0x20
    sead::Buffer<SkeletalAnmSlot> mSkeletalAnmSlots;  // 0x40
    sead::Buffer<MaterialAnmSlot> mMaterialAnmSlots;  // 0x50
    sead::Buffer<SkeletalAnm> mSkeletalAnms;          // 0x60
    sead::Buffer<void*> _70;                          // 0x70
    u8 _80[0xc8 - 0x80];                              // 0x80
};
KSYS_CHECK_SIZE_NX150(ModelAnimation, 0xc8);

}  // namespace gsys
