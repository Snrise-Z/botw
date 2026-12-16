#include "gsys/gsysModelResource.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <math/seadMathCalcCommon.h>
#include <nn/util/util_ResDic.h>

#include <common/aglGPUMemBlock.h>
#include <detail/aglPrivateResource.h>
#include <g3d/aglNW4FToNN.h>
#include <nn/g3d/ResBoneVisibilityAnimData.h>
#include <nn/g3d/ResMaterialAnimData.h>
#include <nn/g3d/ResModelData.h>
#include <nn/g3d/ResSkeletalAnim.h>
#include <nn/g3d/ResSkeletalAnimData.h>

#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelShaderArchive.h"
#include "gsys/gsysORUtil.h"

namespace gsys {

namespace {
/// The memory attribute of the display list block. agl leaves this flag unnamed, so name the raw
/// value here.
constexpr agl::MemoryAttribute cDisplayListMemoryAttribute = static_cast<agl::MemoryAttribute>(1);

/// The extension of a shader archive that is embedded in a .bfres file.
const char* const cShaderArchiveExtension = "bfsha";

/// Suffix that marks a shader archive that is specific to a platform and must be skipped.
const char* const cPlatformShaderArchiveSuffix = "_pc";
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

ModelResource::CreateResult ModelResource::create_(const CreateArg& arg, sead::Heap* heap) {
    ModelResourceMgr::instance()->mCS.lock();

    ModelResourceMgr::SearchResult result;
    if (ModelResourceMgr::instance()->search_(arg.mRes, &result)) {
        ModelResourceMgr::instance()->mCS.unlock();

        while (!result.mResource->isValid())
            ;

        return {result.mResource, false};
    }

    sead::Heap* heap2 = agl::detail::PrivateResource::instance()->getDebugHeap();
    auto* resource = new (heap, 8) ModelResource(arg, heap, heap2);
    ModelResourceMgr::instance()->add_(resource);
    ModelResourceMgr::instance()->mCS.unlock();

    resource->initialize_(heap, heap2);
    return {resource, true};
}

bool ModelResource::isValid() const {
    mCS.lock();
    const bool valid = mFlags & Flag_Initialized;
    mCS.unlock();
    return valid;
}

void ModelResource::destroy(ModelResource* resource) {
    if (resource)
        delete resource;
}

nn::g3d::ResShaderProgram*
ModelResource::searchModelShader(const nn::g3d::ResModel* model,
                                 const G3dResMaterialEx* material) const {
    const nn::g3d::ResMaterial* const res_material = material->getResMaterial();
    for (ModelShaderArchive& archive : mShaderArchives) {
        nn::g3d::ResShaderProgram* program = archive.searchModelShader(model, res_material);
        if (program)
            return program;
    }
    return nullptr;
}

size_t ModelResource::getResFileSize() const {
    return mResFile->GetFileSize();
}

G3dResModelEx* ModelResource::getG3dResModelEx(int index) {
    return &mModels[index];
}

G3dResAnimationEx* ModelResource::getG3dResSkeletalAnmEx(int index) {
    return &mSkeletalAnimations[index];
}

G3dResAnimationEx* ModelResource::getG3dResMaterialAnmEx(MaterialAnmType type, int index) {
    return &mMaterialAnimations[static_cast<s32>(type)][index];
}

s32 ModelResource::searchG3dResSkeletalAnmExIndex(const sead::SafeStringBase<char>& name) const {
    const nn::g3d::ResFile* const res_file = mResFile;
    const char* const str = name.cstr();
    const auto* dict = reinterpret_cast<const nn::util::ResDic*>(res_file->mSkeleAnimDictOffset);
    if (!dict)
        return -1;
    return dict->FindIndex(str);
}

s32 ModelResource::searchG3dResMaterialAnmExIndex(MaterialAnmType type,
                                                  const sead::SafeStringBase<char>& name) const {
    const s32 type_index = static_cast<s32>(type);
    for (s32 i = 0; i < mMaterialAnimationCounts[type_index]; ++i) {
        if (name == mMaterialAnimations[type_index][i].getName())
            return i;
    }
    return -1;
}

void ModelResource::countUpAnimationReferenceCounter() {
    mAnimationReferenceCounter.increment();
}

void ModelResource::countDownAnimationReferenceCounter() {
    mAnimationReferenceCounter.decrement();
}

u32 ModelResource::getAnimationReferenceCounter() const {
    return mAnimationReferenceCounter.load();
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

// NON_MATCHING: clang keeps a few more values live across the large embedded-file scan loop and
// the heap/callback calls, so registers are allocated differently and some stores are scheduled
// earlier than in the original. Every allocation, loop bound and field access is identical (the
// stack frame size matches exactly).
ModelResource::ModelResource(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2)
    : mListNode(), mResFile(nullptr), mModels(nullptr), mTextures(nullptr),
      mSkeletalAnimations(nullptr), mShaderArchiveCount(0), mShaderArchiveArray(nullptr),
      mShaderArchives(), mNameNodes(), mMaterialBuffer(), mBuffer(), mMaterialObjBlock(),
      mDisplayListBlock(), mUsedSize(0), mFlags(0), mCallback(nullptr),
      mAnimationReferenceCounter(0), mCS(), mIndex(0),
      // The texture type doubles as the buffer count; -1 selects the default of two textures.
      mBufferNum(static_cast<u8>(arg.mTextureType == -1 ? 2 : arg.mTextureType)),
      mMaterialObjPool() {
    for (s32 i = 0; i < 6; ++i)
        mMaterialAnimations[i] = nullptr;
    for (s32 i = 0; i < 6; ++i)
        mMaterialAnimationCounts[i] = 0;

    if (!heap)
        heap = sead::HeapMgr::instance()->getCurrentHeap();

    const size_t free_size = heap->getFreeSize();

    ORUtil::setNodeMeta(&mNameNodes[0], ORUtil::Category::Resource, ORUtil::Attribute::Folder,
                        heap2);
    ORUtil::setNodeMeta(&mNameNodes[1], ORUtil::Category::Resource, ORUtil::Attribute::Folder,
                        heap2);

    mCallback = arg.mCallback;
    mResFile = nn::g3d::ResFile::ResCast(arg.mRes);
    agl::g3d::ResFile::Setup(mResFile);

    if (mCallback) {
        const ModelResourceSetupArg setup_arg{mResFile, this};
        mCallback->onCreate(setup_arg, heap);
    }

    if (mResFile->mExternalFileCount != 0) {
        void* archive_infos[0xff];
        s32 archive_num = 0;

        for (s32 i = 0; i < mResFile->mExternalFileCount; ++i) {
            const auto* dict =
                reinterpret_cast<const nn::util::ResDic*>(mResFile->mEmbeddedFilesDictOffset);
            // The dictionary keys are the embedded file names.
            sead::SafeString name(dict->GetKey(i).data());

            sead::FixedSafeString<1024> prefix(sead::SafeString::cEmptyString);
            sead::SafeString extension;
            const char* name_str = name.cstr();
            const s32 name_len = name.calcLength();
            for (s32 j = 0; j < name_len; ++j) {
                if (name_str[j] == '.') {
                    extension = name_str + j + 1;
                    break;
                }
                prefix.append(name_str[j]);
            }

            if (extension == cShaderArchiveExtension &&
                !prefix.endsWith(cPlatformShaderArchiveSuffix)) {
                archive_infos[archive_num++] =
                    reinterpret_cast<void*>(mResFile->mEmbeddedFilesOffset + i * 0x10);
            }
        }

        if (archive_num > 0) {
            auto* archives = new (heap, 8, std::nothrow) ModelShaderArchive[archive_num];
            if (archives) {
                mShaderArchiveCount = archive_num;
                mShaderArchiveArray = archives;
            }
        }

        const s32 total = mShaderArchiveCount + arg.mShaderArchives.size();
        if (total >= 1)
            mShaderArchives.allocBuffer(total, heap, 8);

        for (s32 i = 0; i < mShaderArchiveCount; ++i) {
            mShaderArchives.pushBack(&mShaderArchiveArray[i]);
            mShaderArchiveArray[i].setBinary(*reinterpret_cast<void**>(archive_infos[i]));
        }
        for (s32 i = 0; i < arg.mShaderArchives.size(); ++i)
            mShaderArchives.pushBack(arg.mShaderArchives[i]);
    }

    if (arg.mBindTexture)
        mFlags |= Flag_BindTexture;
    else
        mFlags &= ~Flag_BindTexture;
    if (arg.mCreateShapeInfo)
        mFlags |= Flag_CreateShapeInfo;
    else
        mFlags &= ~Flag_CreateShapeInfo;
    if (arg.mCreateMaterialInfo)
        mFlags |= Flag_CreateMaterialInfo;
    else
        mFlags &= ~Flag_CreateMaterialInfo;
    if (arg.mCreateTextureInfo)
        mFlags |= Flag_CreateTextureInfo;
    else
        mFlags &= ~Flag_CreateTextureInfo;

    if (heap2) {
        // The file name is the resource's human-readable display name; only the node meta uses it.
        sead::FormatFixedSafeString<1024> name(
            // ResFile+0x20 holds the file name; skip its 2-byte length prefix.
            "%s", reinterpret_cast<const char*>(mResFile->mFileNameLength) + 2);
        ORUtil::setNodeMetaIcon(this, ORUtil::Icon::Nw3DEditor1, heap2);
    }

    mUsedSize += free_size - heap->getFreeSize();
}

// NON_MATCHING: the register allocation and the instruction scheduling differ (the model loop
// counter is decremented as a 32-bit value and the base pointer is advanced at a different point,
// and the callback's argument is built after the vtable pointer is loaded), and the two vtable
// pointer stores of the name nodes are two 8-byte stores instead of one 16-byte store. Every call,
// loop bound and field offset is identical (456 vs 452 bytes).
ModelResource::~ModelResource() {
    ModelResourceMgr::instance()->remove_(this);

    if (mShaderArchiveArray != nullptr) {
        delete[] mShaderArchiveArray;
        mShaderArchiveArray = nullptr;
        mShaderArchiveCount = 0;
    }

    mShaderArchives.freeBuffer();

    const s32 model_num = mResFile->mModelCount;
    G3dResModelEx* model = mModels;
    for (s32 i = 0; i < model_num; ++i, ++model)
        model->~G3dResModelEx();

    // The original queries the texture count here and discards the result; the textures live in
    // mBuffer and are released by the resource file below.
    agl::g3d::ResFile::GetTextureCount(mResFile);

    mMaterialBuffer.free();
    mBuffer.free();

    for (s32 i = 0; i < mResFile->mSkeleAnimCount; ++i) {
        auto* anim = reinterpret_cast<nn::g3d::ResSkeletalAnim*>(
            reinterpret_cast<nn::g3d::ResSkeletalAnimData*>(mResFile->mSkeleAnimOffset) + i);
        void* curve_data = anim->ResetCurve();
        if (curve_data != nullptr)
            operator delete[](curve_data);
    }

    mResFile->ReleaseTexture();
    mResFile->Reset();

    if (mCallback != nullptr)
        mCallback->onDestroy(ModelResourceSetupArg{mResFile, this});

    agl::g3d::ResFile::Cleanup(mResFile);
}

// The destructor body is deliberately not empty: the compiler only keeps the vtable pointer store
// (both in this destructor and in the copies it inlines into ~ModelResource) when the destructor
// has a non-trivial body, and the original keeps that store.
ModelResource::NameNode::~NameNode() {
    (void)0;
}

ModelResourceMgr::~ModelResourceMgr() = default;

// NON_MATCHING: the constructor stores the two adjacent float fields with an aligned 4-byte store
// and an 8-byte store, while the original materialised the pair as a single 8-byte store followed
// by a 4-byte store. Every field, its offset and its value is identical.
SEAD_SINGLETON_DISPOSER_IMPL(ModelResourceMgr)

}  // namespace gsys
