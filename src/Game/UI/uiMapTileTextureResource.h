#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResFile;
}

namespace uking::ui {

/// Unrelocates @a res_file and the textures it references.
void unrelocateResFile(nn::g3d::ResFile* res_file);

/// A resource that loads and owns one map tile texture.
class MapTileTextureResource : public ksys::res::Resource {
    SEAD_RTTI_OVERRIDE(MapTileTextureResource, ksys::res::Resource)

public:
    MapTileTextureResource();
    ~MapTileTextureResource() override;

    void doCreate_(u8* buffer, u32 buffer_size, sead::Heap* heap) override;
    void onDestroy_() override;
    // Defined inline in the original: ksys::res::EntryFactory relies on being able to fold the
    // constant into its own getLoadDataAlignment override.
    s32 getLoadDataAlignment() const override { return 0x2000; }
    bool m2_() override;

    nn::ui2d::TextureInfo* getTextureInfo() { return &mTextureInfo; }

private:
    nn::ui2d::TextureInfo mTextureInfo;    // 0x38
    nn::g3d::ResFile* mResFile = nullptr;  // 0x50
    bool mIsLoaded = false;                // 0x58
};
KSYS_CHECK_SIZE_NX150(MapTileTextureResource, 0x60);

}  // namespace uking::ui
