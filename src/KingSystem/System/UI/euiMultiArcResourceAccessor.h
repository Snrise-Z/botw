#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include <nn/gfx/gfx_Device.h>
#include <nn/gfx/gfx_Texture.h>
#include <nn/ui2d/ArcExtractor.h>
#include <nn/ui2d/ui2d_ResourceAccessor.h>
#include <nn/ui2d/ui2d_ShaderContainer.h>
#include <nn/util/util_IntrusiveList.h>

#include "KingSystem/System/UI/ui2dResourceTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace nn::gfx {
class ResTextureFile;
}

namespace nn::ui2d {
class ShaderInfo;
}

namespace eui {

class ArcResourceMgr;
class FontMgr;

/// Resource accessor that looks up assets in the archives held by an ArcResourceMgr.
class MultiArcResourceAccessor : public nn::ui2d::ResourceAccessor {
public:
    MultiArcResourceAccessor(const ArcResourceMgr* arc_resource_mgr, const FontMgr* font_mgr);
    ~MultiArcResourceAccessor() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::ResourceAccessor)

    /// A named texture that has been loaded through the accessor.
    class TextureLink : public nn::util::IntrusiveListNode {
    public:
        explicit TextureLink(const char* name);

        nn::ui2d::ResourceTextureInfo mTextureInfo;  // 0x10
        char* mName;                                 // 0x28
    };
    KSYS_CHECK_SIZE_NX150(TextureLink, 0x30);

    /// An archive the accessor was given, together with the ui2d file table that belongs to it.
    class ArchiveLink : public nn::util::IntrusiveListNode {
    public:
        explicit ArchiveLink(const void* archive_data)
            : mExtractor(archive_data), mResTextureFile(nullptr) {}

        nn::ui2d::ArcExtractor mExtractor;         // 0x10
        nn::gfx::ResTextureFile* mResTextureFile;  // 0x48
    };
    KSYS_CHECK_SIZE_NX150(ArchiveLink, 0x50);

    void attachArchive(void* data, nn::gfx::ResTextureFile* file);
    bool isArchiveAttached(void* data);

    /// Looks up the layout and the animation resource of the layout in the attached archives.
    /// @param size the size of the animation resource is stored here when it is not null.
    /// @return the data of the animation resource, or null if the archives have no such resource.
    void* findAnimationResource(const char* layout_name, const char* anim_name, u32* size);

    void RegisterTextureViewToDescriptorPool(
        bool (*callback)(nn::gfx::DescriptorSlot*,
                         const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
        void* user_data) override;
    void UnregisterTextureViewFromDescriptorPool(
        void (*callback)(nn::gfx::DescriptorSlot*,
                         const nn::gfx::TTextureView<nn::gfx::ApiVariationNvn8>&, void*),
        void* user_data) override;
    void Finalize(nn::gfx::Device* device) override;
    void* FindResourceByName(u64* size, u32 type, const char* name) override;
    nn::font::FontBase* AcquireFont(nn::gfx::Device* device, const char* name) override;
    nn::ui2d::ResourceTextureInfo* AcquireTexture(nn::gfx::Device* device,
                                                  const char* name) override;
    nn::ui2d::ShaderInfo* AcquireShader(nn::gfx::Device* device, const char* name) override;
    bool LoadTexture(nn::ui2d::ResourceTextureInfo* info, nn::gfx::Device* device,
                     const char* name) override;
    bool LoadShader(nn::ui2d::ShaderInfo* info, nn::gfx::Device* device, const char* name) override;

    const ArcResourceMgr* mArcResourceMgr;  // 0x08

private:
    using ArchiveList =
        nn::util::IntrusiveList<ArchiveLink, nn::util::IntrusiveListBaseNodeTraits<ArchiveLink>>;
    using TextureLinkList =
        nn::util::IntrusiveList<TextureLink, nn::util::IntrusiveListBaseNodeTraits<TextureLink>>;

    const FontMgr* mFontMgr;             // 0x10
    nn::ui2d::ShaderContainer mShaders;  // 0x18
    ArchiveList mArchives;               // 0x28
    TextureLinkList mTextureLinks;       // 0x38
};

KSYS_CHECK_SIZE_NX150(MultiArcResourceAccessor, 0x48);

}  // namespace eui
