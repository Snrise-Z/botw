#include <utility/aglDynamicTextureAllocator.h>

#include <mc/seadCoreInfo.h>

namespace agl::utl {

// The NVN target for a 2D array corresponds to cTextureType_1D_Array in this enum.
TextureData* DynamicTextureAllocator::allocArray(DrawContext* draw_context,
                                                 const sead::SafeString& name, TextureFormat format,
                                                 u32 width, u32 height, u32 array_size,
                                                 u32 mip_level_num, GPUMemVoidAddr* gpu_mem_addr,
                                                 AllocateType allocate_type, bool, bool compress) {
    const s32 core_id = sead::CoreInfo::getCurrentCoreId();
    return alloc_(draw_context, &mContexts[core_id], name, format,
                  TextureType::cTextureType_1D_Array, width, height, mip_level_num,
                  MultiSampleType{}, array_size, gpu_mem_addr, true, allocate_type, false,
                  compress);
}

TextureData* DynamicTextureAllocator::allocCube(DrawContext* draw_context,
                                                const sead::SafeString& name, TextureFormat format,
                                                u32 size, u32 mip_level_num,
                                                GPUMemVoidAddr* gpu_mem_addr,
                                                AllocateType allocate_type, bool, bool compress) {
    const s32 core_id = sead::CoreInfo::getCurrentCoreId();
    return alloc_(draw_context, &mContexts[core_id], name, format,
                  TextureType::cTextureType_CubeMap_Array, size, size, mip_level_num,
                  MultiSampleType{}, 1, gpu_mem_addr, true, allocate_type, false, compress);
}

TextureData* DynamicTextureAllocator::allocArrayWithoutContext(
    DrawContext* draw_context, const sead::SafeString& name, TextureFormat format, u32 width,
    u32 height, u32 array_size, u32 mip_level_num, GPUMemVoidAddr* gpu_mem_addr,
    AllocateType allocate_type, bool, bool compress) {
    return alloc_(draw_context, &mContexts[3], name, format, TextureType::cTextureType_1D_Array,
                  width, height, mip_level_num, MultiSampleType{}, array_size, gpu_mem_addr, false,
                  allocate_type, false, compress);
}

TextureData* DynamicTextureAllocator::allocCubeWithoutContext(
    DrawContext* draw_context, const sead::SafeString& name, TextureFormat format, u32 size,
    u32 mip_level_num, GPUMemVoidAddr* gpu_mem_addr, AllocateType allocate_type, bool,
    bool compress) {
    return alloc_(draw_context, &mContexts[3], name, format,
                  TextureType::cTextureType_CubeMap_Array, size, size, mip_level_num,
                  MultiSampleType{}, 1, gpu_mem_addr, false, allocate_type, false, compress);
}

}  // namespace agl::utl
