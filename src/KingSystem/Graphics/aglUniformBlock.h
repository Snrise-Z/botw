#pragma once

#include <basis/seadTypes.h>
#include <nvn/nvn_FuncPtrInline.h>
#include "KingSystem/Graphics/aglGPUMemAddrBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace agl {

class UniformBlock {
public:
    /// Type of a field declared with declare_.
    enum Type {
        Type_F32 = 0,
        Type_Int,
        Type_Vec2,
        Type_Vec3,
        Type_Vec4,
        Type_Mat33,
        Type_Mat44,
        Type_Color,
        Type_Texture2D,
        Type_Texture2DShadow,
    };

    UniformBlock();
    virtual ~UniformBlock();
    void startDeclare(s32 count, sead::Heap* heap);
    void declare_(Type type, s32 count, u64 offset, u64 stride);
    void declare(const UniformBlock& other);
    void create(sead::Heap* heap, s32 type, s32 count);
    void setData_(void* dst, s32 index, const void* data, s32 offset, s32 count) const;
    void destroy();

    void* mBuffer;                 // 0x08
    u8* mGpuAddr;                  // 0x10
    u32 mSize;                     // 0x18
    u32 mStride;                   // 0x1c
    u32 _20;                       // 0x20
    u32 mOffset;                   // 0x24
    agl::GPUMemAddrBase mMemAddr;  // 0x28
    u8 mFlag;                      // 0x40
    u8 mViewIndex;                 // 0x41
    u8 mFlags;                     // 0x42
    u8 _43;                        // 0x43
    u16 mViewStride;               // 0x44
    u8 _48[0x30];                  // 0x48
};
KSYS_CHECK_SIZE_NX150(UniformBlock, 0x78);

}  // namespace agl
