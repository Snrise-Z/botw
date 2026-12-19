#include "gsys/gsysG3dResModelEx.h"

#include <heap/seadHeap.h>

#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysMemBuffer.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelResource.h"
#include "gsys/gsysORUtil.h"

namespace gsys {

G3dResModelEx::G3dResModelEx() : mResource(nullptr), mDisplayListSize(0), mMaterialSize(0) {}

// NON_MATCHING: the destruction loop counters are 32-bit and the object pointers are advanced at a
// slightly different point; the sequence of destructor calls is identical.
G3dResModelEx::~G3dResModelEx() {
    for (s32 i = 0; i < getResModelData()->mMaterialCount; ++i)
        mMaterials[i].setResMaterial(
            reinterpret_cast<nn::g3d::ResMaterial*>(&getResModelData()->mMaterials[i]));
    for (s32 i = 0; i < getResModelData()->mShapeCount; ++i)
        mShapes[i].setResShape(&getResModelData()->mShapes[i]);

    const s32 material_count = getResModelData()->mMaterialCount;
    G3dResMaterialEx* material = mMaterials;
    for (s32 i = 0; i < material_count; ++i, ++material)
        material->~G3dResMaterialEx();
    const s32 shape_count = getResModelData()->mShapeCount;
    G3dResShapeEx* shape = mShapes;
    for (s32 i = 0; i < shape_count; ++i, ++shape)
        shape->~G3dResShapeEx();

    getResModelData()->mEx = nullptr;
}

u64 G3dResModelEx::calcRequiredMemorySize(const nn::g3d::ResModel* res_model) {
    const auto* data = reinterpret_cast<const nn::g3d::ResModelData*>(res_model);

    u64 material_size = 0;
    for (s32 i = 0; i < data->mMaterialCount; ++i)
        material_size += G3dResMaterialEx::calcRequiredMemorySize(
            reinterpret_cast<const nn::g3d::ResMaterial*>(&data->mMaterials[i]));

    u64 shape_size = 0;
    for (s32 i = 0; i < data->mShapeCount; ++i)
        shape_size += G3dResShapeEx::calcRequiredMemorySize(&data->mShapes[i]);

    return material_size + sizeof(G3dResModelEx) + shape_size;
}

// NON_MATCHING: register allocation and the ordering of the material/shape array stores differ;
// the allocation, construction and initialisation of every element is identical.
void G3dResModelEx::initialize(ModelResource* resource, nn::g3d::ResModel* res_model,
                               MemBuffer* buffer, sead::Heap* heap1, sead::Heap* heap2) {
    mResource = resource;
    mResModel = res_model;

    getResModelData()->mEx = this;
    mAutoAnimation.setResource(resource->getResFile(), res_model);

    const s32 material_count = getResModelData()->mMaterialCount;
    if (material_count != 0) {
        G3dResMaterialEx* material = static_cast<G3dResMaterialEx*>(
            buffer->alloc(material_count * sizeof(G3dResMaterialEx), 8));
        for (s32 i = 0; i < material_count; ++i)
            new (material + i) G3dResMaterialEx();
        mMaterials = material;
    } else {
        mMaterials = nullptr;
    }

    for (s32 i = 0; i < getResModelData()->mMaterialCount; ++i)
        mMaterials[i].initialize(
            this, reinterpret_cast<nn::g3d::ResMaterial*>(&getResModelData()->mMaterials[i]), heap1,
            heap2);

    const s32 shape_count = getResModelData()->mShapeCount;
    if (shape_count != 0) {
        G3dResShapeEx* shape =
            static_cast<G3dResShapeEx*>(buffer->alloc(shape_count * sizeof(G3dResShapeEx), 8));
        for (s32 i = 0; i < shape_count; ++i)
            new (shape + i) G3dResShapeEx();
        mShapes = shape;
    } else {
        mShapes = nullptr;
    }

    for (s32 i = 0; i < getResModelData()->mShapeCount; ++i) {
        auto* res_shape = &getResModelData()->mShapes[i];
        mShapes[i].initialize(this, res_shape, &mMaterials[res_shape->mMaterialIndex], buffer,
                              heap2);
        mShapes[i].mFlags =
            (mResource->getFlags() & 2) ? (mShapes[i].mFlags | 1) : (mShapes[i].mFlags & ~1);
    }

    u64 material_size = 0;
    if (getResModelData()->mMaterialCount != 0) {
        IModelResourceCallback* callback = mResource->getCallback();
        for (s32 i = 0; i < getResModelData()->mMaterialCount; ++i) {
            updateMaterial(i, nullptr, sead::BitFlag<u32>(0), callback, heap1);
            material_size += mMaterials[i].getMemorySize();
        }
    }

    u64 display_list_size = 0;
    for (s32 i = 0; i < getResModelData()->mShapeCount; ++i)
        display_list_size += mShapes[i].calcRequiredDisplayListSize();

    mMaterialSize = material_size;
    mDisplayListSize = display_list_size;

    ORUtil::setNodeMetaIcon(this, ORUtil::Icon::Nw3DEditor2, heap2);
}

void G3dResModelEx::update(ModelNW* model, const ModelShaderArchive* archive,
                           sead::BitFlag<u32> flag, IModelResourceCallback* callback,
                           sead::Heap* heap) {
    u64 material_size = 0;
    for (s32 i = 0; i < getResModelData()->mMaterialCount; ++i) {
        updateMaterial(i, model, flag, callback, heap);
        material_size += mMaterials[i].getMemorySize();
    }

    u64 display_list_size = 0;
    for (s32 i = 0; i < getResModelData()->mShapeCount; ++i)
        display_list_size += mShapes[i].calcRequiredDisplayListSize();

    mMaterialSize = material_size;
    mDisplayListSize = display_list_size;

    if (model != nullptr)
        ModelMgr::instance()->editAll(this);
}

// NON_MATCHING: the offset memory address is materialised at a different point of the loop;
// the per-shape display list setup and the accumulated offset are identical.
u64 G3dResModelEx::setDisplayListMemory(agl::GPUMemAddr<u8> addr, u64 size) {
    u64 offset = 0;
    for (s32 i = 0; i < getResModelData()->mShapeCount; ++i) {
        agl::GPUMemAddrBase current_base(addr, static_cast<int>(offset));
        agl::GPUMemAddr<u8> current = *reinterpret_cast<agl::GPUMemAddr<u8>*>(&current_base);
        offset += mShapes[i].setDisplayListMemory(
            &mMaterials[getResModelData()->mShapes[i].mMaterialIndex], current, size - offset);
    }
    return offset;
}

void G3dResModelEx::updateShaderKey(int index) {
    if (getResModelData()->mMaterialCount == 0)
        return;

    s32 key = 0;
    if (index == -1) {
        for (s32 mat = 0; mat < getResModelData()->mMaterialCount; ++mat) {
            for (s32 i = 0; i < getResModelData()->mShapeCount; ++i) {
                if (getResModelData()->mShapes[i].mMaterialIndex != mat)
                    continue;
                mShapes[i].updateKey(key, &mMaterials[mat]);
                ++key;
            }
        }
    } else {
        for (s32 mat = 0; mat < getResModelData()->mMaterialCount; ++mat) {
            if (getResModelData()->mShapeCount == 0)
                continue;
            if (mat == index) {
                for (s32 i = 0; i < getResModelData()->mShapeCount; ++i) {
                    if (getResModelData()->mShapes[i].mMaterialIndex != mat)
                        continue;
                    mShapes[i].updateKey(key, &mMaterials[mat]);
                    ++key;
                }
            } else {
                for (s32 i = 0; i < getResModelData()->mShapeCount; ++i) {
                    if (getResModelData()->mShapes[i].mMaterialIndex == mat)
                        ++key;
                }
            }
        }
    }
}

u8 G3dResModelEx::getBufferNum() const {
    return mResource->getBufferNum();
}

void G3dResModelEx::countUpReferenceCounter() {
    mReferenceCounter.increment();
}

void G3dResModelEx::countDownReferenceCounter() {
    mReferenceCounter.decrement();
}

}  // namespace gsys
