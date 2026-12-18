#include "gsys/gsysModelUnitDrawArray.h"

#include <basis/seadNew.h>
#include <common/aglDisplayList.h>
#include <common/aglDrawContext.h>
#include <detail/aglUniformBlock.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <nn/g3d/g3d_ResMesh.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Graphics/aglOcclusionQuerySphere3f.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysG3dResShaderProgramEx.h"
#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysIModelMgrCallback.h"
#include "gsys/gsysMemBuffer.h"
#include "gsys/gsysModelDrawObj.h"
#include "gsys/gsysModelDrawObjStream.h"
#include "gsys/gsysModelDynamicEnvInfo.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderUnitNW.h"
#include "gsys/gsysModelRenderUnitNWArray.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysORUtil.h"
#include "lght/aglLocalLightMapObj.h"

namespace gsys {

namespace {

/// Sorts \a nodes with a heap sort. \a compare selects the order the heap is built in.
template <typename Compare>
void heapSort(const ModelDrawObj** nodes, s32 num, Compare compare) {
    if (num <= 1)
        return;

    s32 i = num / 2;
    do {
        const ModelDrawObj* node = nodes[i - 1];
        s32 hole = i;
        for (s32 child = 2 * hole; child <= num; child = 2 * hole) {
            if (child < num && compare(nodes[child - 1], nodes[child]))
                ++child;
            const ModelDrawObj* child_node = nodes[child - 1];
            if (!compare(node, child_node))
                break;
            nodes[hole - 1] = child_node;
            hole = child;
        }
        nodes[hole - 1] = node;
        --i;
    } while (i > 0);

    s32 n = num;
    do {
        const s32 end = n - 1;
        const ModelDrawObj* node = nodes[end];
        nodes[end] = nodes[0];
        s32 hole = 1;
        for (s32 child = 2; child <= end; child = 2 * hole) {
            if (child < end && compare(nodes[child - 1], nodes[child]))
                ++child;
            const ModelDrawObj* child_node = nodes[child - 1];
            if (!compare(node, child_node))
                break;
            nodes[hole - 1] = child_node;
            hole = child;
        }
        nodes[hole - 1] = node;
        --n;
    } while (n >= 2);
}

}  // namespace

ModelUnitDrawArray::CreateArg::CreateArg()
    : mNumDrawUnits(1), mCreateDrawObjs(true), mCreateLocalLightMap(true) {}

ModelUnitDrawArray::ModelUnitDrawArray()
    : mUnit(nullptr), mDrawData(nullptr), mNumDrawUnits(0), mSize(0), mDrawObjects(nullptr),
      mNumDrawStreams(0), mDrawStreams(nullptr), mMatrix(sead::Matrix34f::ident) {}

ModelUnitDrawArray::~ModelUnitDrawArray() {
    if (mDrawObjects) {
        ModelDrawObj::freeBuffer(mDrawObjects, mNumDrawUnits);
        if (mFlags.isOn(Flag::OwnsDrawObjects) && mDrawObjects)
            operator delete(mDrawObjects);
    }

    if (mDrawStreams) {
        delete[] mDrawStreams;
        mDrawStreams = nullptr;
        mNumDrawStreams = 0;
    }
}

// NON_MATCHING: instruction selection and register allocation differ throughout (the reset_ and
// createLocalLightMapObj helpers are inlined differently); every allocation, loop bound and value
// written is identical.
bool ModelUnitDrawArray::initialize_(ModelUnit* unit, const CreateArg& arg, sead::Heap* heap,
                                     sead::Heap* debug_heap) {
    mUnit = unit;

    ModelNW* model = sead::DynamicCast<ModelNW>(unit);

    if (arg.mNumDrawUnits >= 1) {
        if (arg.mCreateDrawObjs) {
            MemBuffer buffer;
            u8* buffer_ptr = static_cast<u8*>(buffer.tryAlloc(
                heap, arg.mNumDrawUnits * (sizeof(ModelDrawObj) + sizeof(ModelDrawObj*)), 8));
            if (!buffer_ptr)
                return false;

            mFlags.set(Flag::OwnsDrawObjects);
            mDrawData = buffer_ptr + arg.mNumDrawUnits * sizeof(ModelDrawObj);
            mNumDrawUnits = arg.mNumDrawUnits;

            mDrawObjects = static_cast<ModelDrawObj*>(
                buffer.alloc(arg.mNumDrawUnits * sizeof(ModelDrawObj), 8));
            for (int i = 0; i < arg.mNumDrawUnits; ++i)
                new (&mDrawObjects[i]) ModelDrawObj;

            ModelDrawObj::CreateArg draw_obj_arg;
            draw_obj_arg.mNumViews = mUnit->getViewNum();
            if (model) {
                draw_obj_arg.mNumRenderViews = model->mBufferNum;
                draw_obj_arg.mUseDynamicEnv = model->mDynamicEnvInfo != nullptr;
            } else {
                draw_obj_arg.mNumRenderViews = 1;
                draw_obj_arg.mUseDynamicEnv = false;
            }
            ModelDrawObj::initialize(mDrawObjects, arg.mNumDrawUnits, draw_obj_arg, heap);

            for (int i = 0; i < arg.mNumDrawUnits; ++i)
                static_cast<ModelDrawObj**>(mDrawData)[mSize++] = &mDrawObjects[i];
        }

        setSize(arg.mNumDrawUnits);
    }

    const s32 num_views = mUnit->getViewNum();
    if (num_views >= 1) {
        DrawStream* streams = new (heap, 8, std::nothrow) DrawStream[num_views];
        if (streams) {
            mNumDrawStreams = num_views;
            mDrawStreams = streams;
        }
    }

    for (u32 i = 0; i < mNumDrawStreams; ++i)
        mDrawStreams[i].mDrawData = nullptr;

    if (arg.mCreateLocalLightMap)
        createLocalLightMapObj(heap);

    IModelMgrCallback* callback = ModelMgr::instance()->getCallback();
    if (callback)
        callback->onAddModelUnitDrawArray(mUnit, this, heap);

    ORUtil::setNodeMeta(this, ORUtil::Category::Detail, ORUtil::Attribute::Setting, debug_heap);

    reset_();
    return true;
}

void ModelUnitDrawArray::setSize(int size) {
    ModelUnit* unit = mUnit;
    mSize = size;
    unit->mShapeNum = unit->getShapeNum() + size;
}

int ModelUnitDrawArray::getSize() const {
    return mSize;
}

bool ModelUnitDrawArray::isZSortEnabled() const {
    return mFlags.isOn(Flag::ZSort);
}

// The draw objects of a view are only sorted when the array queues them z-sorted and when the
// stream stores them as records. The order depends on whether the unit is drawn translucently.
//
// NON_MATCHING: register allocation, address materialisation and the spelling of the floating
// point conditions differ throughout the heap sort; the comparisons, the loop structure and the
// values written are identical.
void ModelUnitDrawArray::sort(int view_index) {
    DrawStream* stream =
        mNumDrawStreams > static_cast<u32>(view_index) ? &mDrawStreams[view_index] : mDrawStreams;

    // Without z-sorting the stream draws the draw units that are bound to the array.
    if (!mFlags.isOn(Flag::ZSort) || stream->mStream.storesRecords()) {
        stream->mDrawData = mDrawData;
        return;
    }

    const ModelDrawObj** objects = stream->mStream.mObjectList;
    const s32 num = stream->mStream.getCount();

    if (mFlags.isOn(Flag::Translucent)) {
        heapSort(objects, num, [view_index](const ModelDrawObj* a, const ModelDrawObj* b) {
            return a->mViewInfos[view_index].mValue2 < b->mViewInfos[view_index].mValue2;
        });
    } else {
        heapSort(objects, num, [view_index](const ModelDrawObj* a, const ModelDrawObj* b) {
            return a->mViewInfos[view_index].mValue2 >= b->mViewInfos[view_index].mValue2;
        });
    }

    stream->mDrawData = objects;
}

void ModelUnitDrawArray::flushUBO(int index) {
    sead::Matrix34f matrix;
    sead::Vector3f scale;
    mUnit->getBoneLocalMatrix(&matrix, &scale, 0);
    matrix.scaleBases(scale.x, scale.y, scale.z);

    ModelDrawObj* draw_obj = static_cast<ModelDrawObj**>(mDrawData)[index];
    for (int i = 0; i < draw_obj->mNumRenderViews; ++i) {
        draw_obj->updateMtx(reinterpret_cast<const sead::Vector3f&>(*mUnit->mUnitBoundPtr),
                            mUnit->mUnitBoundPtr->w, matrix);
    }
}

void ModelUnitDrawArray::updateLocalMatrix(bool local_matrix_update) {
    sead::Vector3f scale;
    mUnit->getBoneLocalMatrix(&mMatrix, &scale, 0);
    mMatrix.scaleBases(scale.x, scale.y, scale.z);
    mFlags.change(Flag::LocalMatrixUpdate, local_matrix_update);
}

// The light map objects of the draw objects can only refer to the light map of the unit they were
// created for.
bool ModelUnitDrawArray::createLocalLightMapObj(sead::Heap* heap) {
    ModelNW* model = static_cast<ModelNW*>(mUnit);
    if (model && model->getReferenceLocalLightMapObj()) {
        for (int i = 0; i < mSize; ++i)
            static_cast<ModelDrawObj**>(mDrawData)[i]->mDynamicEnvInfo->createLocalLightMapObj(
                heap);
    }
    return true;
}

void ModelUnitDrawArray::bind(const ModelScene* scene) {
    ModelNW* model = sead::DynamicCast<ModelNW>(mUnit);

    for (int i = 0; i < mSize; ++i) {
        ModelDrawObj* draw_obj = static_cast<ModelDrawObj**>(mDrawData)[i];
        ModelDynamicEnvInfo* model_env_info = model ? model->mDynamicEnvInfo : nullptr;
        if (draw_obj && model_env_info && draw_obj->mDynamicEnvInfo)
            draw_obj->mDynamicEnvInfo->mLightMapIndex = model_env_info->mLightMapIndex;
    }
}

void ModelUnitDrawArray::reset_() {
    mFlags.reset(Flag::Translucent);

    for (int i = 0; i < mUnit->getMaterialNum(); ++i) {
        // A material with a translucent render state makes the unit be drawn back to front.
        const u32 render_state = mUnit->getMaterialInfo(i).mRenderStateBit & 7;
        if (render_state - 2 <= 2) {
            mFlags.set(Flag::Translucent);
            return;
        }
    }
}

// NON_MATCHING: the original returns the render unit through a branch and a temporary, ours folds
// the same choice into a conditional select; the calls and the tested values are identical.
ModelRenderUnitNW* ModelUnitDrawArray::createModelRenderUnitNW_(int shape_index, sead::Heap* heap) {
    ModelNW* model = sead::DynamicCast<ModelNW>(mUnit);
    if (!model)
        return nullptr;

    ModelNW::RenderUnitInitData init_data;
    init_data.mValid = false;

    ModelRenderUnitNW* unit =
        model->createRenderUnit_(shape_index, &init_data, sizeof(ModelRenderUnitNWArray), heap);
    if (!unit)
        return nullptr;

    new (unit) ModelRenderUnitNWArray;
    if (!model->initRenderUnit_(unit, shape_index, init_data, heap))
        return nullptr;

    if (!unit->resetShader(heap))
        unit = nullptr;
    return unit;
}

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

template int ModelUnitDrawArray::drawEachNode_<false, false, false>(ModelRenderCache* cache,
                                                                    const ModelRenderUnitNW* unit,
                                                                    int mesh_index, u32 lod) const;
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
