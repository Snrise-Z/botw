#include "gsys/gsysG3dResShapeEx.h"

#include <basis/seadNew.h>
#include <codec/seadHashCRC16.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <nn/g3d/g3d_ResMesh.h>

#include <common/aglGPUMemBlock.h>

#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysModelAssignRenderInfo.h"
#include "gsys/gsysModelRenderState.h"

namespace gsys {

// gsys::G3dResShapeEx's destructor lives in a translation unit that has not been decompiled yet, so
// nothing references the destructor of the shape's assign-info array. Construct and destroy an
// instance to force the array's special members to be emitted. This function intentionally has
// external linkage so that the compiler cannot discard it.
void forceAssignInfoArrayInstantiation() {
    [[maybe_unused]] sead::UnsafeArray<gsys::G3dResShapeEx::AssignInfo, 60> assignInfos;
}

void G3dResShapeEx::calcShaderInfo(ModelEnum::ShaderAssignType assign_type, int index,
                                   ShaderInfo* info) const {
    // The shape does not collect statistics about its shader assignments.
    *info = ShaderInfo();
}

// NON_MATCHING: the loop indices are kept as 64-bit values and the assign info and display list
// addresses are advanced instead of being recomputed from the index, so the stack slots and the
// register allocation differ; the same memory is allocated, the same render infos are constructed
// and the same display lists are set up.
void G3dResShapeEx::createShapeDL(sead::UnsafeArray<ModelAssignRenderInfo*, 60>* infos,
                                  sead::Heap* heap) const {
    const u64 render_info_size = static_cast<u64>(mInstanceCount) * sizeof(ModelAssignRenderInfo);

    u8* render_info_memory = nullptr;
    if (render_info_size + mRequiredDisplayListSize != 0) {
        render_info_memory = new (heap, 8) u8[render_info_size + sizeof(agl::GPUMemBlock<u8>)];
    }

    agl::GPUMemAddr<u8> display_list_addr;
    if (mRequiredDisplayListSize != 0) {
        agl::GPUMemBlock<u8>* block =
            new (render_info_memory + render_info_size) agl::GPUMemBlock<u8>;
        block->allocBuffer_(mRequiredDisplayListSize, heap, 4, agl::MemoryAttribute::CommandMemory);
        display_list_addr = agl::GPUMemAddr<u8>(*block, 0);
    }

    s32 render_info_num = 0;
    for (s32 i = 0; i < infos->size(); ++i) {
        const AssignInfo& assign_info = mAssignInfos[i];

        if (assign_info.mShaderProgram.getResShaderProgram() == nullptr) {
            (*infos)[i] = &sEmptyAssignRenderInfo;
            continue;
        }

        if (assign_info.mRenderInfoIndex != i) {
            (*infos)[i] = (*infos)[assign_info.mRenderInfoIndex];
            continue;
        }

        ModelAssignRenderInfo* render_info =
            new (render_info_memory + render_info_num * sizeof(ModelAssignRenderInfo))
                ModelAssignRenderInfo;
        ++render_info_num;

        const u16 display_list_size = assign_info.mDisplayListSize;
        if (display_list_size != 0) {
            const s32 buffer_num = mBufferNum;
            u32 offset = assign_info.mDisplayListOffset;
            for (s32 j = 0; j < buffer_num; ++j) {
                agl::DisplayList& display_list = render_info->getDisplayLists()[j];
                display_list.setDisplayName(mName.cstr());
                agl::GPUMemAddrBase addr(display_list_addr, static_cast<int>(offset));
                display_list.setBuffer(*reinterpret_cast<agl::GPUMemAddr<u8>*>(&addr),
                                       display_list_size);
                offset += display_list_size;
            }
        }

        (*infos)[i] = render_info;
    }
}

// NON_MATCHING: the assign info loop keeps its index as a 64-bit value and advances the assign
// info pointer instead of recomputing the address from a 32-bit index; the destroyed render infos,
// the cleared array entries and the freed memory are identical.
void G3dResShapeEx::destroyShapeDL(sead::UnsafeArray<ModelAssignRenderInfo*, 60>* infos) const {
    ModelAssignRenderInfo* render_infos = nullptr;
    for (s32 i = 0; i < infos->size(); ++i) {
        if (mAssignInfos[i].mRenderInfoIndex == i) {
            ModelAssignRenderInfo* render_info = (*infos)[i];
            if (render_info->getResShaderProgram() != nullptr) {
                if (render_infos == nullptr)
                    render_infos = render_info;
                // All render infos share one allocation, which is freed as a whole below.
                render_info->~ModelAssignRenderInfo();
            }
        }
        (*infos)[i] = nullptr;
    }

    if (render_infos == nullptr)
        return;

    // The display list block was created right after the render infos, in the same allocation.
    if (mRequiredDisplayListSize != 0)
        reinterpret_cast<agl::GPUMemBlock<u8>*>(render_infos + mInstanceCount)->freeBuffer();
    operator delete(render_infos);
}

// The size of a single display list is capped to the size of the renderer's display list buffers.
constexpr u64 cMaxDisplayListBufferSize = 0x400000;

// NON_MATCHING: the loop keeps a plain offset into the mesh array instead of an offset already
// biased to the sub mesh count, the display list pointer is loaded after the draw context is
// constructed, and the address fields of the display list buffer are stored just before the buffer
// is set instead of right after they are read. The same display lists are set up, the same sub
// meshes are drawn with the same buffers and the same offsets are accumulated.
u64 G3dResShapeEx::setDisplayListMemory(const G3dResMaterialEx* material, agl::GPUMemAddr<u8> addr,
                                        u64 size) {
    u64 offset = 0;

    // The shape records one display list per LOD level, unless it draws no instance of its own.
    if ((mFlags & Flag_NoInstanceDisplayList) == 0 && mResShape->mLod != 0) {
        for (s32 i = 0; i < mResShape->mLod; ++i) {
            agl::DrawContext draw_context;
            agl::DisplayList& display_list = mDisplayLists[i];
            draw_context.setCommandBuffer(&display_list);

            agl::GPUMemAddrBase buffer_addr(addr, static_cast<int>(offset));
            display_list.setBuffer(*reinterpret_cast<agl::GPUMemAddr<u8>*>(&buffer_addr),
                                   sead::MathSizeT::min(size - offset, cMaxDisplayListBufferSize));

            if (display_list.beginDisplayList()) {
                nn::g3d::ResMesh* mesh = mResShape->mResMesh + i;
                mesh->DrawSubMesh(draw_context.getCommandBuffer(), 0, mesh->subMeshCount, 1);
                display_list.endDisplayList();
            }

            offset += (static_cast<u64>(display_list.getUsedSize()) + 3) & ~u64(3);
        }
    }

    // The display lists of the material's resources are recorded after the instance display lists.
    if (mDisplayListSize != 0) {
        agl::GPUMemAddrBase buffer_addr(addr, static_cast<int>(offset));
        mDisplayListMemAddr = *reinterpret_cast<agl::GPUMemAddr<u8>*>(&buffer_addr);
        updateResourceDL(material);
        offset += mDisplayListSize;
    }

    return offset;
}

// NON_MATCHING: the mask flag is shifted into place once and the hash bits are shifted out before
// being or'ed in, where the original shifts the flag in both arms and merges the hash bits in a
// single step; the computed key is identical.
void G3dResShapeEx::updateKey(int index, const G3dResMaterialEx* material) {
    const bool is_mask = material->getRenderState().getMode() == ModelRenderState::Mode::Mask;
    const u16 mask_flag = is_mask ? 0x8000 : 0;

    // Bit 0x400 of the material's shader options selects the assign info that the name hash of the
    // shader program is taken from.
    const AssignInfo& assign_info = mAssignInfos[(material->getFlags() & 0x400) != 0 ? 8 : 0];
    const G3dResShaderProgramEx* shader_program = assign_info.mShaderProgram.getShaderProgram();

    // The name hash of a slot without a shader program is kept as it is, apart from the flag bit.
    u16 key;
    if (shader_program != nullptr) {
        const u16 hash =
            static_cast<u16>(sead::HashCRC16::calcHash(&shader_program, sizeof(shader_program)));
        key = static_cast<u16>((mNameHash & 7) | ((hash & 0xfff) << 3) | mask_flag);
    } else {
        key = static_cast<u16>((mNameHash & 0x3fff) | mask_flag);
    }

    mKey = key;
}

}  // namespace gsys
