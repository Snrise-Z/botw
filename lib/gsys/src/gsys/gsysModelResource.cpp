#include "gsys/gsysModelResource.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <math/seadMathCalcCommon.h>

#include <common/aglGPUMemBlock.h>
#include <detail/aglPrivateResource.h>
#include <g3d/aglNW4FToNN.h>
#include <nn/g3d/ResBoneVisibilityAnimData.h>
#include <nn/g3d/ResMaterialAnimData.h>
#include <nn/g3d/ResModelData.h>
#include <nn/g3d/ResSkeletalAnimData.h>

#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelShaderArchive.h"

namespace gsys {

namespace {
/// The memory attribute of the display list block. agl leaves this flag unnamed, so name the raw
/// value here.
constexpr agl::MemoryAttribute cDisplayListMemoryAttribute = static_cast<agl::MemoryAttribute>(1);
}  // namespace

ModelResource::CreateArg::CreateArg(void* res) : mRes(res), mShaderArchives() {
    mShaderArchives.setBuffer(0x100, mShaderArchiveBuffer);
    mBindTexture = true;
    mCreateShapeInfo = true;
    mCreateMaterialInfo = false;
    mCreateTextureInfo = false;
    mTextureType = -1;
    mCallback = nullptr;
}

void ModelResource::CreateArg::pushBack(ModelShaderArchive* shader) {
    mShaderArchives.pushBack(shader);
}

// NON_MATCHING: clang allocates registers and schedules instructions differently throughout this
// large function; the stack frame, the loop counters and the temporaries that survive across calls
// end up in different places. Every allocation, loop bound and field access is identical.
void ModelResource::initialize_(sead::Heap* heap, sead::Heap* heap2) {
    mCS.lock();

    if (!heap)
        heap = sead::HeapMgr::instance()->getCurrentHeap();

    if (!(mFlags & Flag_BindTexture)) {
        IModelMgrCallback* callback = ModelMgr::instance()->getCallback();
        if (callback)
            callback->onInitializeModelResource(this);
    } else {
        agl::g3d::ResFile::BindTexture(mResFile, mResFile);
    }

    // Amount of memory the model extensions require.
    auto* res_models = reinterpret_cast<nn::g3d::ResModelData*>(mResFile->mModels);
    size_t model_memory_size = 0;
    for (s32 i = 0; i < mResFile->mModelCount; ++i)
        model_memory_size += G3dResModelEx::calcRequiredMemorySize(
            reinterpret_cast<nn::g3d::ResModel*>(&res_models[i]));

    const s32 texture_count = agl::g3d::ResFile::GetTextureCount(mResFile);

    // Group the animations by material animation type in a temporary table so that the type
    // specific arrays can be sized and filled below.
    const s32 cMaxAnimsPerType = 0x400;
    sead::Heap* work_heap = agl::detail::PrivateResource::instance()->getWorkHeap();
    AnimEntry* anim_table = static_cast<AnimEntry*>(work_heap->tryAlloc(0x18000, 8));

    s32 string_table_size = 0;

    for (s32 i = 0; i < mResFile->mMatAnimCount; ++i) {
        auto* anim = &reinterpret_cast<nn::g3d::ResMaterialAnimData*>(mResFile->mMatAnims)[i];
        const char* name = anim->mName.Get()->GetData();

        MaterialAnmType type;
        sead::FixedSafeString<1024> suffix;
        if (G3dResAnimationEx::getMaterialAnmTypeBySuffix(name, &type, &suffix)) {
            string_table_size += suffix.calcLength() + 1;
            if (!(mFlags & Flag_CreateShapeInfo))
                type = MaterialAnmType::Fsp;
        } else {
            type = MaterialAnmType::Fsp;
        }

        const s32 type_index = static_cast<s32>(type);
        AnimEntry& entry =
            anim_table[type_index * cMaxAnimsPerType + mMaterialAnimationCounts[type_index]];
        entry.mAnimation = anim;
        entry.mName = name;
        ++mMaterialAnimationCounts[type_index];
    }

    for (s32 i = 0; i < mResFile->mBoneAnimCount; ++i) {
        auto* anim =
            &reinterpret_cast<nn::g3d::ResBoneVisibilityAnimData*>(mResFile->mBoneVisiOffset)[i];
        const char* name = anim->mName.Get()->GetData();

        MaterialAnmType type;
        sead::FixedSafeString<1024> suffix;
        if (G3dResAnimationEx::getMaterialAnmTypeBySuffix(name, &type, &suffix)) {
            string_table_size += suffix.calcLength() + 1;
            if (!(mFlags & Flag_CreateShapeInfo))
                type = MaterialAnmType::Fvb;
        } else {
            type = MaterialAnmType::Fvb;
        }

        const s32 type_index = static_cast<s32>(type);
        AnimEntry& entry =
            anim_table[type_index * cMaxAnimsPerType + mMaterialAnimationCounts[type_index]];
        entry.mAnimation = anim;
        entry.mName = name;
        ++mMaterialAnimationCounts[type_index];
    }

    size_t anim_count = mResFile->mSkeleAnimCount;
    for (s32 type = 0; type < 6; ++type)
        anim_count += mMaterialAnimationCounts[type];

    const size_t buffer_size = texture_count * 8 + model_memory_size +
                               ((string_table_size + 7) & ~size_t(7)) +
                               anim_count * sizeof(G3dResAnimationEx);
    mBuffer.tryAlloc(heap, buffer_size, 8);

    const size_t free_size_before = heap->getFreeSize();

    if (mResFile->mSkeleAnimCount != 0) {
        const s32 count = mResFile->mSkeleAnimCount;
        auto* animations =
            static_cast<G3dResAnimationEx*>(mBuffer.alloc(count * sizeof(G3dResAnimationEx), 8));
        for (s32 i = 0; i < count; ++i)
            new (animations + i) G3dResAnimationEx();
        mSkeletalAnimations = animations;

        for (s32 i = 0; i < mResFile->mSkeleAnimCount; ++i) {
            auto* anim =
                &reinterpret_cast<nn::g3d::ResSkeletalAnimData*>(mResFile->mSkeleAnimOffset)[i];
            animations[i].setResAnimation(anim);
            animations[i].updateNameHash(anim->mName.Get()->GetData());
        }
    }

    for (s32 type = 0; type < 6; ++type) {
        if (mMaterialAnimationCounts[type] == 0)
            continue;

        auto* animations = static_cast<G3dResAnimationEx*>(
            mBuffer.alloc(mMaterialAnimationCounts[type] * sizeof(G3dResAnimationEx), 8));
        for (s32 i = 0; i < mMaterialAnimationCounts[type]; ++i)
            new (animations + i) G3dResAnimationEx();
        mMaterialAnimations[type] = animations;

        for (s32 i = 0; i < mMaterialAnimationCounts[type]; ++i)
            animations[i].setResAnimation(anim_table[type * cMaxAnimsPerType + i].mAnimation);
    }

    for (s32 type = 0; type < 6; ++type) {
        if (mMaterialAnimationCounts[type] == 0)
            continue;

        for (s32 i = 0; i < mMaterialAnimationCounts[type]; ++i) {
            AnimEntry& entry = anim_table[type * cMaxAnimsPerType + i];
            if (mFlags & Flag_CreateMaterialInfo) {
                sead::FixedSafeString<1024> suffix;
                MaterialAnmType parsed_type;
                if (G3dResAnimationEx::getMaterialAnmTypeBySuffix(entry.mName, &parsed_type,
                                                                  &suffix)) {
                    const s32 name_size = suffix.calcLength() + 1;
                    char* name = static_cast<char*>(mBuffer.alloc(name_size, 1));
                    sead::BufferedSafeString(name, name_size).copy(suffix);
                    entry.mName = name;
                }
            }
            mMaterialAnimations[type][i].updateNameHash(entry.mName);
        }
    }

    work_heap->free(anim_table);

    for (u32 i = 0; i < mShaderArchiveCount; ++i)
        mShaderArchiveArray[i].setup(heap, heap2);

    if (mResFile->mModelCount != 0) {
        const s32 count = mResFile->mModelCount;
        auto* models = static_cast<G3dResModelEx*>(mBuffer.alloc(count * sizeof(G3dResModelEx), 8));
        for (s32 i = 0; i < count; ++i)
            new (models + i) G3dResModelEx();
        mModels = models;

        size_t total_display_list_size = 0;
        size_t total_material_size = 0;
        for (s32 i = 0; i < mResFile->mModelCount; ++i) {
            models[i].initialize(this, reinterpret_cast<nn::g3d::ResModel*>(&res_models[i]),
                                 &mBuffer, heap, heap2);
            total_display_list_size += models[i].getDisplayListSize();
            total_material_size += models[i].getMaterialSize();
        }

        if (total_material_size != 0) {
            mMaterialBuffer.tryAlloc(heap, total_material_size, 8);

            size_t material_obj_size = 0;
            for (s32 i = 0; i < mResFile->mModelCount; ++i) {
                const u32 material_count = res_models[i].mMaterialCount;
                if (material_count == 0)
                    continue;

                G3dResMaterialEx* materials = models[i].getMaterials();
                for (u32 j = 0; j < material_count; ++j)
                    material_obj_size += sead::MathSizeT::roundUp(
                        materials[j].setupMaterialObj(&mMaterialBuffer), 0x100);
            }

            if (material_obj_size != 0) {
                mMaterialObjBlock.allocBuffer_(material_obj_size, heap, 0x100,
                                               agl::MemoryAttribute::CpuUncached);
                agl::GPUMemAddrBase addr(mMaterialObjBlock, 0);
                mMaterialObjBlock.initializeGfxMemoryPool(&mMaterialObjPool);

                u64 offset = 0;
                for (s32 i = 0; i < mResFile->mModelCount; ++i) {
                    const u32 material_count = res_models[i].mMaterialCount;
                    if (material_count == 0)
                        continue;

                    G3dResMaterialEx* materials = models[i].getMaterials();
                    for (u32 j = 0; j < material_count; ++j)
                        offset += materials[j].setupMaterialObjBlock(&mMaterialObjPool, offset);
                }
            }

            if (total_display_list_size != 0) {
                mDisplayListBlock.allocBuffer_((total_display_list_size + 0x203) & ~size_t(3), heap,
                                               4, cDisplayListMemoryAttribute);
                agl::GPUMemAddrBase base_addr(mDisplayListBlock, 0);

                u64 offset = 0;
                for (s32 i = 0; i < mResFile->mModelCount; ++i) {
                    agl::GPUMemAddrBase addr(base_addr, static_cast<int>(offset));
                    offset += models[i].setDisplayListMemory(
                        *reinterpret_cast<agl::GPUMemAddr<u8>*>(&addr),
                        total_display_list_size + 0x200 - offset);
                }
            }
        }
    }

    const s32 texture_num = agl::g3d::ResFile::GetTextureCount(mResFile);
    if (texture_num > 0) {
        auto** textures = static_cast<nn::gfx::ResTexture**>(
            mBuffer.alloc(texture_num * sizeof(nn::gfx::ResTexture*), 8));
        mTextures = textures;
        textures[0] = &agl::g3d::ResFile::GetTexture(mResFile, 0);
        for (s32 i = 1; i < texture_num; ++i)
            textures[i] = &agl::g3d::ResFile::GetTexture(mResFile, i);
    }

    const size_t free_size_after = heap->getFreeSize();
    mUsedSize += free_size_before - free_size_after;
    mFlags |= Flag_Initialized;

    mCS.unlock();
}

// The member's destructor is elided by the optimiser, so it is called explicitly to keep the
// virtual pointer update the original destructor performs.
ModelResource::NameNode::~NameNode() {
    mName.~SafeStringBase();
}

ModelResourceMgr::~ModelResourceMgr() = default;

// NON_MATCHING: the constructor stores the two adjacent float fields with an aligned 4-byte store
// and an 8-byte store, while the original materialised the pair as a single 8-byte store followed
// by a 4-byte store. Every field, its offset and its value is identical.
SEAD_SINGLETON_DISPOSER_IMPL(ModelResourceMgr)

}  // namespace gsys
