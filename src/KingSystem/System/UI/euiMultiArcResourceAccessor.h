#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_ResourceAccessor.h>
#include <nn/util/util_IntrusiveList.h>

#include "KingSystem/System/UI/ui2dResourceTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace nn::gfx {
class ResTextureFile;
}

namespace eui {

class ArcResourceMgr;
class FontMgr;

/// Resource accessor that looks up assets in the archives held by an ArcResourceMgr.
class MultiArcResourceAccessor : public nn::ui2d::ResourceAccessor {
public:
    MultiArcResourceAccessor(const ArcResourceMgr* arc_resource_mgr, const FontMgr* font_mgr);

    NN_RUNTIME_TYPEINFO(nn::ui2d::ResourceAccessor)

    /// A named texture that has been loaded through the accessor.
    class TextureLink : public nn::util::IntrusiveListNode {
    public:
        explicit TextureLink(const char* name);

    private:
        nn::ui2d::ResourceTextureInfo mTextureInfo;  // 0x10
        char* mName;                                 // 0x28
    };
    KSYS_CHECK_SIZE_NX150(TextureLink, 0x30);

    void attachArchive(void* data, nn::gfx::ResTextureFile* file);
    bool isArchiveAttached(void* data);

    ArcResourceMgr* mArcResourceMgr;  // 0x08

private:
    u8 _10[0x48 - 0x10];  // 0x10
};

KSYS_CHECK_SIZE_NX150(MultiArcResourceAccessor, 0x48);

}  // namespace eui
