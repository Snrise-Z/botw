#include "gsys/gsysModelUnitDrawArray.h"

#include <common/aglDisplayList.h>
#include <common/aglDrawContext.h>
#include <detail/aglUniformBlock.h>
#include <nn/g3d/g3d_ResMesh.h>
#include <nvn/nvn_FuncPtrInline.h>

#include "KingSystem/Graphics/aglOcclusionQuerySphere3f.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysG3dResShaderProgramEx.h"
#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelDrawObj.h"
#include "gsys/gsysModelDrawObjStream.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderUnitNW.h"
#include "lght/aglLocalLightMapObj.h"

namespace gsys {

// Draws one shape of the cache. The occlusion query is only tested when the cache was set up to
// load it and the shape is drawn either through its recorded display list or through its sub
// meshes.
template <bool tOcclusionQuery, bool tDisplayList>
void ModelUnitDrawArray::drawShape_(agl::DrawContext* draw_context, ModelRenderCache* cache,
                                    s32 shape_index, const agl::cull::OcclusionQuery* query) const {
    G3dResShapeEx* shape = cache->mLoadedShape;
    if (shape_index >= shape->getResShape()->mLod)
        return;

    NVNcommandBuffer* command_buffer =
        draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
    if (tOcclusionQuery) {
        const NVNbufferAddress query_addr =
            nvnBufferGetAddress(&query->getBufferObj()) + query->mCounterIndex * 0x20;
        nvnCommandBufferSetRenderEnableConditional(
            command_buffer, NVN_CONDITIONAL_RENDER_MODE_RENDER_IF_NOT_EQUAL, query_addr);
    }

    if (tDisplayList) {
        const NVNcommandHandle& handle = shape->getDisplayLists()[shape_index].getCommandHandle();
        nvnCommandBufferCallCommands(command_buffer, 1, &handle);
    } else {
        nn::g3d::ResMesh* mesh = shape->getResShape()->mResMesh + shape_index;
        mesh->DrawSubMesh(draw_context->getCommandBuffer(), 0, mesh->subMeshCount, 1);
    }

    if (tOcclusionQuery)
        nvnCommandBufferSetRenderEnable(command_buffer, 1);
}

// The draw iteration is split into two flavours by tObjectStream: the one that walks the per-view
// draw stream (falling back to the bound draw objects when the stream does not store records) and
// the one that walks the bound draw objects directly and frustum-culls them. The shape draw itself
// selects the occlusion query test and the display list.
//
// NON_MATCHING: register allocation and instruction scheduling differ throughout, the
// object-stream loop lowers its continue and failure-return edges through a shared status value
// instead of separate branches, and the display list command handle is passed through a copy
// because DisplayList::getCommandHandle returns by value. The tested values, the counts and the
// calls are identical.
template <bool tOcclusionQuery, bool tDisplayList, bool tObjectStream>
int ModelUnitDrawArray::drawEachNode_(ModelRenderCache* cache, const ModelRenderUnitNW* unit,
                                      int mesh_index, u32 lod) const {
    if (tObjectStream) {
        const u8 view_index = cache->mViewIndex;
        DrawStream* stream =
            mNumDrawStreams > view_index ? &mDrawStreams[view_index] : mDrawStreams;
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
                    lightmap_location =
                        &cache->mLoadedShaderProgram->getLocalLightMapSamplerLocation();
                    uniform_location =
                        &cache->mLoadedShaderProgram->getInstanceUniformBlockLocation();
                }

                if (entry.mLightMap != nullptr)
                    entry.mLightMap->getTextureSampler().activate(draw_context, *lightmap_location,
                                                                  0, true);

                agl::UniformBlock* block = entry.mUniformBlock;
                u64 addr = nvnBufferGetAddress(block->getBufferObj()) +
                           (entry.mSlot + block->mViewStride * block->mViewIndex) * block->mStride;
                block->setUniform(draw_context, reinterpret_cast<u64>(&addr), *uniform_location, 0,
                                  block->mSize);

                drawShape_<tOcclusionQuery, tDisplayList>(draw_context, cache, entry.mType,
                                                          entry.mOcclusionQuery);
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

            drawShape_<tOcclusionQuery, tDisplayList>(draw_context, cache, view_info.mFlag0,
                                                      &draw_obj->mOcclusionQuery);
            ++drawn;
        }
        return drawn;
    }

    // The direct path frustum-culls every bound draw object before it draws it.
    const s32 num = mSize;
    if (num < 1)
        return 0;

    // The effect draw objects store one visibility bit per view; the double shift matches the
    // original.
    const u32 view_mask = 1u << (1u << cache->mViewIndex);
    const agl::cull::ViewFrustumCulling* culling =
        &cache->mContext->mViews[cache->mPassViewProjIndex].mCulling;
    agl::DrawContext* draw_context = cache->mDrawContext;

    ModelDrawObj* const* draw_objs = static_cast<ModelDrawObj* const*>(mDrawData);
    const agl::ShaderLocation* lightmap_location = nullptr;
    const agl::ShaderLocation* uniform_location = nullptr;
    s32 drawn = 0;
    for (s32 i = 0; i < num; ++i) {
        ModelDrawObj* draw_obj = draw_objs[i];
        if ((draw_obj->mFlags & 1) == 0)
            continue;
        if ((draw_obj->mShapeIndex & view_mask) == 0)
            continue;
        if ((draw_obj->mRenderFlags & lod) != 0)
            continue;
        if (!culling->isInside(draw_obj->mOcclusionQuery.mCenter,
                               draw_obj->mOcclusionQuery.mRadius))
            continue;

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

        drawShape_<tOcclusionQuery, tDisplayList>(draw_context, cache, mesh_index,
                                                  &draw_obj->mOcclusionQuery);
        ++drawn;
    }
    return drawn;
}

template int ModelUnitDrawArray::drawEachNode_<false, false, true>(ModelRenderCache* cache,
                                                                   const ModelRenderUnitNW* unit,
                                                                   int mesh_index, u32 lod) const;
template int ModelUnitDrawArray::drawEachNode_<false, true, false>(ModelRenderCache* cache,
                                                                   const ModelRenderUnitNW* unit,
                                                                   int mesh_index, u32 lod) const;
template int ModelUnitDrawArray::drawEachNode_<false, true, true>(ModelRenderCache* cache,
                                                                  const ModelRenderUnitNW* unit,
                                                                  int mesh_index, u32 lod) const;
template int ModelUnitDrawArray::drawEachNode_<true, false, false>(ModelRenderCache* cache,
                                                                   const ModelRenderUnitNW* unit,
                                                                   int mesh_index, u32 lod) const;
template int ModelUnitDrawArray::drawEachNode_<true, false, true>(ModelRenderCache* cache,
                                                                  const ModelRenderUnitNW* unit,
                                                                  int mesh_index, u32 lod) const;
template int ModelUnitDrawArray::drawEachNode_<true, true, false>(ModelRenderCache* cache,
                                                                  const ModelRenderUnitNW* unit,
                                                                  int mesh_index, u32 lod) const;
template int ModelUnitDrawArray::drawEachNode_<true, true, true>(ModelRenderCache* cache,
                                                                 const ModelRenderUnitNW* unit,
                                                                 int mesh_index, u32 lod) const;

}  // namespace gsys
