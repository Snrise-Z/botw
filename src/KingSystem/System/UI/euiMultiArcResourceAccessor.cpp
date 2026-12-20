#include "KingSystem/System/UI/euiMultiArcResourceAccessor.h"

#include <cstddef>
#include <new>
#include <nn/gfx/gfx_ResTexture.h>
#include <nn/ui2d/ui2d_Layout.h>
#include <nn/ui2d/ui2d_Util.h>
#include <nn/util.h>
#include <nn/util/util_ResDic.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringBuilder.h>

#include "KingSystem/System/UI/euiFontMgr.h"

namespace eui {

namespace {

/// Allocates a block of memory in the layout's memory pool.
void* allocateLayoutMemory(size_t size, size_t alignment) {
    return nn::ui2d::Layout::AllocateMemory(size, alignment);
}

}  // namespace

MultiArcResourceAccessor::MultiArcResourceAccessor(const ArcResourceMgr* arc_resource_mgr,
                                                   const FontMgr* font_mgr)
    : mArcResourceMgr(arc_resource_mgr), mFontMgr(font_mgr) {}

MultiArcResourceAccessor::~MultiArcResourceAccessor() {
    for (auto it = mTextureLinks.begin(); it != mTextureLinks.end();) {
        TextureLink* link = &*it++;
        nn::ui2d::Layout::FreeMemory(link->mName);
        nn::ui2d::Layout::FreeMemory(link);
    }

    for (auto it = mArchives.begin(); it != mArchives.end();) {
        ArchiveLink* link = &*it++;
        link->~ArchiveLink();
        nn::ui2d::Layout::FreeMemory(link);
    }
}

// NON_MATCHING: the node is linked into the list through insert(), which emits the link stores in
// a different order than the original's push_front (nn::util::IntrusiveList::push_front is only
// declared in this repository's SDK headers); the resulting list is the same.
void MultiArcResourceAccessor::attachArchive(void* data, nn::gfx::ResTextureFile* file) {
    void* memory = allocateLayoutMemory(sizeof(ArchiveLink), 4);
    auto* link = static_cast<ArchiveLink*>(memory);
    if (memory != nullptr)
        link = new (memory) ArchiveLink(data);
    link->mResTextureFile = file;
    mArchives.insert(mArchives.begin(), *link);
}

bool MultiArcResourceAccessor::isArchiveAttached(void* data) {
    for (ArchiveLink& link : mArchives) {
        if (link.mExtractor.GetArchiveData() == data)
            return true;
    }

    return false;
}

// NON_MATCHING: the loop is rotated: the node advance is emitted at the bottom of the loop and
// the first node is tested in the entry block; the calls and the order of the checks are identical.
void MultiArcResourceAccessor::RegisterTextureViewToDescriptorPool(
    bool (*callback)(nn::gfx::DescriptorSlot*,
                     const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
    void* user_data) {
    for (TextureLink& link : mTextureLinks) {
        nn::ui2d::ResourceTextureInfo& info = link.mTextureInfo;
        if (info.mTextureSlot.value == static_cast<u64>(-1)) {
            callback(nn::gfx::DescriptorSlot::DataToAccessor(info.mTextureSlot),
                     info.GetTextureView(), user_data);
        }
    }
}

void MultiArcResourceAccessor::UnregisterTextureViewFromDescriptorPool(
    void (*callback)(nn::gfx::DescriptorSlot*,
                     const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
    void* user_data) {
    for (TextureLink& link : mTextureLinks) {
        nn::ui2d::ResourceTextureInfo& info = link.mTextureInfo;
        callback(nn::gfx::DescriptorSlot::DataToAccessor(info.mTextureSlot), info.GetTextureView(),
                 user_data);
        info.mTextureSlot.value = static_cast<u64>(-1);
    }
}

void MultiArcResourceAccessor::Finalize(nn::gfx::Device* device) {
    for (TextureLink& link : mTextureLinks) {
        nn::ui2d::ResourceTextureInfo& info = link.mTextureInfo;
        info.Finalize(device);
    }

    mShaders.Finalize(device);
    nn::ui2d::ResourceAccessor::Finalize(device);
}

nn::font::FontBase* MultiArcResourceAccessor::AcquireFont(nn::gfx::Device* device,
                                                          const char* name) {
    // The font manager hands the fonts out as const pointers, but the accessor returns them
    // mutable.
    return const_cast<nn::font::FontBase*>(mFontMgr->tryGetFont(name));
}

// NON_MATCHING: the node is linked into the list through insert(), which emits the link stores in
// a different order than the original's push_front (nn::util::IntrusiveList::push_front is only
// declared in this repository's SDK headers); the resulting list is the same.
nn::ui2d::ResourceTextureInfo* MultiArcResourceAccessor::AcquireTexture(nn::gfx::Device* device,
                                                                        const char* name) {
    for (TextureLink& link : mTextureLinks) {
        // Texture names are compared up to 128 characters.
        bool same_name = true;
        for (s32 i = 0; i < 128; ++i) {
            if (name[i] != link.mName[i]) {
                same_name = false;
                break;
            }
            if (name[i] == '\0')
                break;
        }
        if (same_name)
            return &link.mTextureInfo;
    }

    void* memory = allocateLayoutMemory(sizeof(TextureLink), 4);
    auto* link = static_cast<TextureLink*>(memory);
    if (memory != nullptr)
        link = new (memory) TextureLink(name);
    mTextureLinks.insert(mTextureLinks.begin(), *link);
    LoadTexture(&link->mTextureInfo, device, name);
    return &link->mTextureInfo;
}

nn::ui2d::ShaderInfo* MultiArcResourceAccessor::AcquireShader(nn::gfx::Device* device,
                                                              const char* name) {
    nn::ui2d::ShaderInfo* shader = mShaders.FindShaderByName(name);
    if (shader == nullptr) {
        shader = mShaders.RegisterShader(name, false);
        if (shader != nullptr)
            LoadShader(shader, device, name);
    }
    return shader;
}

void* MultiArcResourceAccessor::FindResourceByName(u64* size, u32 type, const char* name) {
    sead::FixedStringBuilder<256> path;

    {
        const char type_name[5] = {static_cast<char>(type >> 24), static_cast<char>(type >> 16),
                                   static_cast<char>(type >> 8), static_cast<char>(type)};
        path.copy(type_name, 4);
    }
    path.append("/", 1);
    path.append(name, -1);

    for (ArchiveLink& link : mArchives) {
        nn::ui2d::ArcExtractor& extractor = link.mExtractor;

        nn::ui2d::ArcFileInfo info{};
        const s32 id = extractor.ConvertPathToEntryId(path.cstr());
        if (id < 0)
            continue;

        void* data = extractor.GetFileFast(&info, id);
        if (data == nullptr)
            continue;

        if (size != nullptr)
            *size = info.mSize;
        return data;
    }

    return nullptr;
}

// NON_MATCHING: after the archive search loop the compiler keeps an explicit test of the found
// archive instead of branching straight to the failure path on the one path where the search ran
// out of archives; the archives are counted by a walk because nn::util::IntrusiveList::size is
// only declared in this repository's SDK headers.
void* MultiArcResourceAccessor::findAnimationResource(const char* layout_name,
                                                      const char* anim_name, u32* size) {
    sead::FixedStringBuilder<256> path;

    s32 num_archives = 0;
    for (ArchiveLink& link : mArchives)
        ++num_archives;

    // The archive that holds the layout holds the animation resource as well.
    nn::ui2d::ArcExtractor* extractor = nullptr;
    if (num_archives == 1) {
        extractor = &mArchives.begin()->mExtractor;
    } else {
        path.copy("blyt/", 5);
        path.append(layout_name, -1);
        path.append(".bflyt", 6);

        for (ArchiveLink& link : mArchives) {
            nn::ui2d::ArcExtractor& candidate = link.mExtractor;

            nn::ui2d::ArcFileInfo info{};
            const s32 id = candidate.ConvertPathToEntryId(path.cstr());
            if (id < 0)
                continue;

            if (candidate.GetFileFast(&info, id) == nullptr)
                continue;

            extractor = &candidate;
            break;
        }
    }

    if (extractor == nullptr)
        return nullptr;

    path.copy("anim/", 5);
    path.append(layout_name, -1);
    path.append("_", 1);
    path.append(anim_name, -1);
    path.append(".bflan", 6);

    nn::ui2d::ArcFileInfo info{};
    const s32 id = extractor->ConvertPathToEntryId(path.cstr());
    if (id < 0)
        return nullptr;

    void* data = extractor->GetFileFast(&info, id);
    if (data == nullptr)
        return nullptr;

    if (size != nullptr)
        *size = info.mSize;
    return data;
}

bool MultiArcResourceAccessor::LoadTexture(nn::ui2d::ResourceTextureInfo* info,
                                           nn::gfx::Device* device, const char* name) {
    for (ArchiveLink& link : mArchives) {
        nn::gfx::ResTextureFile* res_file = link.mResTextureFile;
        if (res_file == nullptr)
            continue;

        // GetTextureDic() is inlined in the original, but only declared in the SDK headers.
        const nn::util::ResDic* dic = res_file->ToData().textureContainerData.pTextureDic.Get();
        const s32 index = dic->FindIndex(name);
        if (index == nn::util::ResDic::Npos)
            continue;

        // GetResTexture() is inlined in the original as well.
        nn::gfx::ResTexture* texture =
            res_file->ToData().textureContainerData.pTexturePtrArray.Get()[index].Get();
        return nn::ui2d::LoadTexture(info, device, texture);
    }

    return false;
}

bool MultiArcResourceAccessor::LoadShader(nn::ui2d::ShaderInfo* info, nn::gfx::Device* device,
                                          const char* name) {
    s32 blend0;
    s32 blend1;
    if (nn::ui2d::ConvertArchiveShaderNameToBlends(&blend0, &blend1, name)) {
        // The shaders of the archive are stored in the archive's shader file; the variation table
        // of that file tells which of the variations the blend modes of the name select.
        for (ArchiveLink& link : mArchives) {
            nn::ui2d::ArcExtractor& extractor = link.mExtractor;

            nn::ui2d::ArcFileInfo file_info{};
            s32 id = extractor.ConvertPathToEntryId("bgsh/__ArchiveShader.bnsh");
            if (id < 0)
                continue;

            void* shader_data = extractor.GetFileFast(&file_info, id);
            if (shader_data == nullptr || file_info.mSize == 0)
                continue;

            id = extractor.ConvertPathToEntryId("bgsh/__ArchiveShader.bushvt");
            if (id < 0)
                continue;

            const void* variation_table = extractor.GetFileFast(&file_info, id);
            if (variation_table == nullptr || file_info.mSize == 0)
                continue;

            if (nn::ui2d::SearchShaderVariationIndexFromTable(variation_table, blend0, blend1) ==
                -1)
                continue;

            nn::ui2d::LoadArchiveShader(info, device, shader_data, variation_table, nullptr, 0, 0);
            return true;
        }

        return false;
    }

    char shader_name[256];
    nn::util::SNPrintf(shader_name, sizeof(shader_name), "ArchiveShader-%s.bnsh", name);

    u64 size = 0;
    void* shader_data = FindResourceByName(&size, 0x62677368, shader_name);
    if (shader_data == nullptr && size == 0)
        return false;

    nn::ui2d::LoadArchiveShader(info, device, shader_data, nullptr, nullptr, 0, 0);
    return true;
}

// NON_MATCHING: the texture info's vtable pointer and the -1 sentinel are held in the swapped pair
// of temporaries, so the pairing of the two stores that initialise them is swapped as well; the
// stored values, the calls and the control flow are identical.
MultiArcResourceAccessor::TextureLink::TextureLink(const char* name) : mName(nullptr) {
    sead::SafeString name_str(name);
    const s32 length = name_str.calcLength();

    char* buffer = static_cast<char*>(allocateLayoutMemory(length + 1, 4));
    mName = buffer;

    sead::BufferedSafeString buffer_str(buffer, length + 1);
    buffer_str.copy(name_str);
}

}  // namespace eui
