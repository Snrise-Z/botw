#include "gsys/gsysModelResource.h"

#include <gfx/nin/seadGraphicsNvn.h>
#include <nn/gfx/gfx_Sampler.h>
#include <nn/gfx/gfx_SamplerInfo.h>
#include <nn/util/util_ResDic.h>
#include <nn/util/util_StringView.h>

#include <driver/aglNVNMgr.h>
#include <g3d/aglNW4FToNN.h>
#include <g3d/aglResMaterial.h>
#include <nn/g3d/g3d_ResModelData.h>

#include "gsys/gsysG3dResModelEx.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysORUtil.h"

namespace gsys {

// NON_MATCHING: clang folds the index of the sampler filter loop into the address computation and
// drops one sign extension of that index, so a few registers and the position of the first two
// loads of the loop body differ; the same filters are cleared and the same string copy is inlined.
void ModelResourceMgr::initialize(sead::Heap*, sead::Heap* heap2) {
    for (s32 i = 0; i < 8; ++i) {
        mSamplerFilters[i].mEnabled = 0;
        mSamplerFilters[i].mName.copy(sead::SafeStringBase<char>::cEmptyString);
    }

    ORUtil::setNodeMeta(this, ORUtil::Category::Resource, heap2);
}

// NON_MATCHING: sead::ListImpl::sort in this repository is a merge sort, so the three resource list
// sorts are emitted as out-of-line calls of one shared mergeSortImpl_ instantiation taking the
// predicate as a function pointer, instead of the insertion sort the original inlines into this
// function with each predicate devirtualised. The predicates, the sampler rebuild and every flag
// request are identical.
void ModelResourceMgr::update(sead::Heap* heap) {
    mFlags.testAndClear(Flag_ResourcesChanged);

    if (mFlags.isOn(Flag_SortResources)) {
        mCS.lock();

        switch (mSortMode) {
        case SortMode_None:
            mResources.sort([](const ModelResource*, const ModelResource*) { return 0; });
            break;
        case SortMode_Index:
            mResources.sort([](const ModelResource* lhs, const ModelResource* rhs) {
                return lhs->mIndex - rhs->mIndex;
            });
            break;
        case SortMode_FileSize:
            mResources.sort([](const ModelResource* lhs, const ModelResource* rhs) {
                return static_cast<s32>(rhs->getResFileSize() - lhs->getResFileSize());
            });
            break;
        default:
            break;
        }

        for (ModelResource& resource : mResources) {
            if ((mTextureDictOptions & SetupOption_TextureDictModeMask) ==
                SetupOption_TextureDictResolve)
                agl::g3d::ResFile::GetTextureCount(resource.getResFile());
        }

        mFlags.reset(Flag_SortResources);
        mCS.unlock();
    }

    if (mFlags.isOn(Flag_RequestSamplerUpdate)) {
        mCS.lock();

        // When no sampler filter is enabled, the samplers of every texture slot are rebuilt with
        // the override settings; otherwise only the slots whose texture name matches an enabled
        // filter are.
        const bool no_filter_enabled =
            !mSamplerFilters[0].mEnabled && !mSamplerFilters[1].mEnabled &&
            !mSamplerFilters[2].mEnabled && !mSamplerFilters[3].mEnabled &&
            !mSamplerFilters[4].mEnabled && !mSamplerFilters[5].mEnabled &&
            !mSamplerFilters[6].mEnabled && !mSamplerFilters[7].mEnabled;

        for (ModelResource& resource : mResources) {
            for (s32 i = 0; i < resource.getModelCount(); ++i) {
                G3dResModelEx* model = resource.getG3dResModelEx(i);
                const nn::g3d::ResModelData* model_data = model->getResModelData();
                for (s32 j = 0; j < model_data->mMaterialCount; ++j) {
                    nn::g3d::ResMaterialData* material = &model_data->mMaterials[j];
                    for (s32 k = 0; k < material->mSamplerCount; ++k) {
                        sead::SafeStringBase<char> texture_name(
                            agl::g3d::ResMaterial::GetTextureName(
                                reinterpret_cast<const nn::g3d::ResMaterial*>(material), k));

                        bool use_override = no_filter_enabled;
                        for (s32 l = 0; l < 8; ++l) {
                            if (mSamplerFilters[l].mEnabled &&
                                texture_name.findIndex(mSamplerFilters[l].mName) != -1) {
                                use_override = true;
                                break;
                            }
                        }
                        if (!use_override)
                            continue;

                        nn::gfx::SamplerInfo* info = &material->mSamplerInfoArray[k];
                        if (mSamplerOverrideFlags.isOn(SamplerOverride_LodBias))
                            info->SetLodBias(mLodBias);
                        if (mSamplerOverrideFlags.isOn(SamplerOverride_MinLod))
                            info->SetMinLod(mMinLod);
                        if (mSamplerOverrideFlags.isOn(SamplerOverride_MaxLod))
                            info->SetMaxLod(mMaxLod);
                        if (mSamplerOverrideFlags.isOn(SamplerOverride_FilterMode)) {
                            u16 filter_mode = static_cast<u16>(info->GetFilterMode());
                            if (mMaxAnisotropy > 1)
                                filter_mode |= nn::gfx::detail::FilterModeBit_Anisotropic;
                            else
                                filter_mode &= ~nn::gfx::detail::FilterModeBit_Anisotropic;
                            filter_mode &= ~nn::gfx::detail::FilterModeBit_MipFilterMask;
                            filter_mode |= mSamplerOverrideFlags.isOn(SamplerOverride_MipFilter) ?
                                               nn::gfx::detail::FilterModeBit_MipLinear :
                                               nn::gfx::detail::FilterModeBit_MipPoint;
                            info->SetFilterMode(static_cast<nn::gfx::FilterMode>(filter_mode));
                            info->SetMaxAnisotropy(mMaxAnisotropy);
                        }

                        nn::gfx::detail::SamplerImpl<nn::gfx::ApiVariationNvn8>* sampler =
                            &material->mSamplerArray[k];
                        sampler->Finalize(sead::GraphicsNvn::instance()->getDevice());
                        sampler->Initialize(sead::GraphicsNvn::instance()->getDevice(), *info);
                        material->mSamplerIdArray[k] =
                            agl::driver::NVNMgr::instance()->registerSampler(
                                static_cast<const NVNsampler*>(sampler->ToData()->pNvnSampler),
                                nullptr);
                    }
                }
            }
        }

        for (s32 i = 0; i < 8; ++i)
            mSamplerFilters[i].mEnabled = 0;
        mFlags.reset(Flag_RequestSamplerUpdate);
        mFlags.set(Flag_SamplersUpdated);

        mCS.unlock();
    }

    if (mFlags.isOn(Flag_SamplersUpdated)) {
        ModelMgr::instance()->syncChangeResoruce();
        mFlags.reset(Flag_SamplersUpdated);
    }

    if (mFlags.isOn(Flag_RequestResourceCheck)) {
        mFlags.reset(Flag_RequestResourceCheck);

        mCS.lock();
        for (ModelResource& resource : mResources) {
            if (resource.getFlags() & ModelResource::Flag_UpdateRequested) {
                mFlags.set(Flag_ResourceUpdateRequested);
                break;
            }
        }
        mCS.unlock();
    }

    if (mFlags.isOn(Flag_RequestShaderBindResetWithFlag)) {
        resetShaderBind(1, heap);
        ModelMgr::instance()->editAll();
        mFlags.reset(Flag_RequestShaderBindResetWithFlag);
    }

    if (mFlags.isOn(Flag_RequestShaderBindReset)) {
        resetShaderBind(0, heap);
        ModelMgr::instance()->editAll();
        mFlags.reset(Flag_RequestShaderBindReset);
    }
}

// NON_MATCHING: the stack frame is 16 bytes smaller and the callee-saved registers that hold the
// list cursor, the model and the resource are assigned differently; the original also recomputes
// the list end pointer from the resource list offset on every iteration while this build compares
// against a bound computed once before the walk. Every call (including getG3dResModelEx()), field
// access and comparison is the same.
void ModelResourceMgr::resetShaderBind(u32 flag, sead::Heap* heap) {
    mCS.lock();

    // The Mii face model uses a shader of its own, so its binding is left alone.
    const sead::SafeStringBase<char> mii_face("MiiFace");

    for (ModelResource& resource : mResources) {
        for (s32 i = 0; i < resource.getModelCount(); ++i) {
            G3dResModelEx* model = resource.getG3dResModelEx(i);
            if (mii_face == model->getName())
                continue;

            model->update(nullptr, nullptr, flag, resource.getCallback(), heap);
        }
    }

    mCS.unlock();
}

void ModelResourceMgr::add_(ModelResource* resource) {
    mCS.lock();

    resource->mIndex = mNextResourceIndex++;
    mResources.pushBack(resource);

    if ((mTextureDictOptions & SetupOption_TextureDictModeMask) == SetupOption_TextureDictResolve)
        agl::g3d::ResFile::GetTextureCount(resource->getResFile());
    mFlags.set(Flag_ResourcesChanged);

    mCS.unlock();
}

bool ModelResourceMgr::search_(const void* key, SearchResult* result) {
    mCS.lock();

    bool found = false;
    for (ModelResource& resource : mResources) {
        if (resource.getResFile() == key) {
            if (result)
                result->mResource = &resource;
            found = true;
            break;
        }
    }

    mCS.unlock();
    return found;
}

// NON_MATCHING: the result of the search is carried into one shared exit in the original, whereas
// clang here gives each exit its own unlock-and-return sequence; the node pointer is also
// recomputed on every iteration instead of being kept. The same node is erased and the same flag
// is raised.
bool ModelResourceMgr::remove_(ModelResource* resource) {
    mCS.lock();

    for (ModelResource& current : mResources) {
        if (&current == resource) {
            mResources.erase(&current);
            mFlags.set(Flag_ResourcesChanged);
            mCS.unlock();
            return true;
        }
    }

    mCS.unlock();
    return false;
}

// NON_MATCHING: the result of the search is carried into one shared exit in the original, whereas
// clang here gives each exit its own unlock-and-return sequence; every load, comparison and loop
// bound is identical.
bool ModelResourceMgr::isExist(const nn::g3d::ResModel* model) const {
    mCS.lock();

    for (const ModelResource& resource : mResources) {
        const nn::g3d::ResFile* res_file = resource.getResFile();
        for (s32 i = 0; i < res_file->mModelCount; ++i) {
            if (reinterpret_cast<const nn::g3d::ResModel*>(
                    &reinterpret_cast<const nn::g3d::ResModelData*>(res_file->mModels)[i]) ==
                model) {
                mCS.unlock();
                return true;
            }
        }
    }

    mCS.unlock();
    return false;
}

// NON_MATCHING: the result of the search is carried into one shared exit in the original, whereas
// clang here gives each exit its own unlock-and-return sequence; the same nodes are compared.
bool ModelResourceMgr::isExist(const ModelResource* resource) const {
    mCS.lock();

    bool exists = false;
    for (const ModelResource& current : mResources) {
        if (&current == resource) {
            exists = true;
            break;
        }
    }

    mCS.unlock();
    return exists;
}

// NON_MATCHING: the virtual termination call of the name is moved below the dictionary null check,
// the stack frame is smaller and uses fewer callee-saved registers, the list end pointer is
// recomputed on every iteration instead of being kept on the stack, and the index lookup result is
// tested against -1 with a folded comparison; the same resources are scanned with the same
// dictionary lookups.
nn::g3d::ResModel* ModelResourceMgr::searchResModel(const sead::SafeStringBase<char>& name) const {
    mCS.lock();

    nn::g3d::ResModel* result = nullptr;
    for (ModelResource& resource : mResources) {
        // Wait for the resource to finish initializing before its file is inspected.
        while (!resource.isValid()) {
        }

        const nn::g3d::ResFile* res_file = resource.getResFile();
        const auto* dict = reinterpret_cast<const nn::util::ResDic*>(res_file->mModelDictOffset);
        if (!dict)
            continue;

        const s32 index = dict->FindIndex(nn::util::string_view(name.cstr()));
        if (index < 0)
            continue;

        result = reinterpret_cast<nn::g3d::ResModel*>(
            &reinterpret_cast<nn::g3d::ResModelData*>(res_file->mModels)[index]);
        break;
    }

    mCS.unlock();
    return result;
}

}  // namespace gsys
