#include "gsys/gsysModelUnitDrawArray.h"

#include <common/aglDisplayList.h>
#include <common/aglDrawContext.h>
#include <detail/aglUniformBlock.h>
#include <nvn/nvn_FuncPtrInline.h>

#include "KingSystem/Graphics/aglOcclusionQuerySphere3f.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "gsys/gsysG3dResShaderProgramEx.h"
#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelDrawObj.h"
#include "gsys/gsysModelDrawObjStream.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelRenderUnitNW.h"
#include "lght/aglLocalLightMapObj.h"

namespace gsys {

// This translation unit supplies the variant that enables the occlusion query, the shape display
// list and the object stream; the other variants of the template are instantiated by the tasks
// that own them, so only this one is emitted here.
//
// NON_MATCHING: the register allocation and instruction scheduling differ throughout, the
// object-stream loop lowers its continue and failure-return edges through a shared status value
// instead of separate branches, and the display list command handle is passed through a copy
// because DisplayList::getCommandHandle returns by value. The tested values, the counts and the
// calls are identical.
template <bool tOcclusionQuery, bool tDisplayList, bool tObjectStream>
int ModelUnitDrawArray::drawEachNode_(ModelRenderCache* cache, const ModelRenderUnitNW* unit, int,
                                      u32 lod) const {
    const u8 view_index = cache->mViewIndex;
    DrawStream* stream = mNumDrawStreams > view_index ? &mDrawStreams[view_index] : mDrawStreams;
    const u32 view_mask = 1u << cache->mPassViewProjIndex;
    agl::DrawContext* draw_context = cache->mDrawContext;

    if (stream->mStream.storesRecords()) {
        const s32 num = stream->mStream.getCount();
        if (num < 1)
            return 0;

        const ModelDrawObjStream::Entry* entries = stream->mStream.mount();
        const agl::ShaderLocation* lightmap_location = nullptr;
        const agl::ShaderLocation* uniform_location = nullptr;
        s32 drawn = 0;
        for (s32 i = 0; i < num; ++i) {
            const ModelDrawObjStream::Entry& entry = entries[i];
            if ((entry.mValue & view_mask) == 0)
                continue;
            if ((entry.mRenderFlags & lod) != 0)
                continue;

            if (drawn == 0) {
                if (!cache->loadResource(unit))
                    return -1;
                lightmap_location = &cache->mLoadedShaderProgram->getLocalLightMapSamplerLocation();
                uniform_location = &cache->mLoadedShaderProgram->getInstanceUniformBlockLocation();
            }

            if (entry.mLightMap != nullptr)
                entry.mLightMap->getTextureSampler().activate(draw_context, *lightmap_location, 0,
                                                              true);

            agl::UniformBlock* block = entry.mUniformBlock;
            u64 addr = nvnBufferGetAddress(block->getBufferObj()) +
                       (entry.mSlot + block->mViewStride * block->mViewIndex) * block->mStride;
            block->setUniform(draw_context, reinterpret_cast<u64>(&addr), *uniform_location, 0,
                              block->mSize);

            G3dResShapeEx* shape = cache->mLoadedShape;
            if (entry.mType < shape->getResShape()->mLod) {
                const NVNbufferAddress query_addr =
                    nvnBufferGetAddress(&entry.mOcclusionQuery->getBufferObj()) +
                    entry.mOcclusionQuery->mCounterIndex * 0x20;
                NVNcommandBuffer* command_buffer =
                    draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
                nvnCommandBufferSetRenderEnableConditional(
                    command_buffer, NVN_CONDITIONAL_RENDER_MODE_RENDER_IF_NOT_EQUAL, query_addr);
                const NVNcommandHandle& handle =
                    shape->getDisplayLists()[entry.mType].getCommandHandle();
                nvnCommandBufferCallCommands(command_buffer, 1, &handle);
                nvnCommandBufferSetRenderEnable(command_buffer, 1);
            }
            ++drawn;
        }
        return drawn;
    }

    const s32 num = mSize;
    if (num < 1)
        return 0;

    ModelDrawObj* const* draw_objs = static_cast<ModelDrawObj* const*>(mDrawData);
    const agl::ShaderLocation* lightmap_location = nullptr;
    const agl::ShaderLocation* uniform_location = nullptr;
    s32 drawn = 0;
    for (s32 i = 0; i < num; ++i) {
        ModelDrawObj* draw_obj = draw_objs[i];
        const ModelViewInfo& view_info = draw_obj->mViewInfos[view_index];
        if ((view_info.mLevel & view_mask) == 0)
            continue;
        if ((draw_obj->mRenderFlags & lod) != 0)
            continue;

        const u8 display_list_index = view_info.mFlag0;

        if (drawn == 0) {
            if (!cache->loadResource(unit))
                return -1;
            lightmap_location = &cache->mLoadedShaderProgram->getLocalLightMapSamplerLocation();
            uniform_location = &cache->mLoadedShaderProgram->getInstanceUniformBlockLocation();
        }

        if (draw_obj->getReferenceLocalLightMapObj() != nullptr)
            draw_obj->getReferenceLocalLightMapObj()->getTextureSampler().activate(
                draw_context, *lightmap_location, 0, true);

        agl::UniformBlock* block = draw_obj->mUniformBlock;
        const u32 slot = draw_obj->mIndex * draw_obj->mNumRenderViews + draw_obj->mViewIndex;
        u64 addr = nvnBufferGetAddress(block->getBufferObj()) +
                   (slot + block->mViewStride * block->mViewIndex) * block->mStride;
        block->setUniform(draw_context, reinterpret_cast<u64>(&addr), *uniform_location, 0,
                          block->mSize);

        G3dResShapeEx* shape = cache->mLoadedShape;
        if (display_list_index < shape->getResShape()->mLod) {
            const NVNbufferAddress query_addr =
                nvnBufferGetAddress(&draw_obj->mOcclusionQuery.getBufferObj()) +
                draw_obj->mOcclusionQuery.mCounterIndex * 0x20;
            NVNcommandBuffer* command_buffer =
                draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
            nvnCommandBufferSetRenderEnableConditional(
                command_buffer, NVN_CONDITIONAL_RENDER_MODE_RENDER_IF_NOT_EQUAL, query_addr);
            const NVNcommandHandle& handle =
                shape->getDisplayLists()[display_list_index].getCommandHandle();
            nvnCommandBufferCallCommands(command_buffer, 1, &handle);
            nvnCommandBufferSetRenderEnable(command_buffer, 1);
        }
        ++drawn;
    }
    return drawn;
}

template int ModelUnitDrawArray::drawEachNode_<true, true, true>(ModelRenderCache* cache,
                                                                 const ModelRenderUnitNW* unit,
                                                                 int mesh_index, u32 lod) const;

}  // namespace gsys
