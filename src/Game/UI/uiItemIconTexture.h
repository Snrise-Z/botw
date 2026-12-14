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

/// A resource that loads and owns one item icon texture.
class ItemIconTexture : public ksys::res::Resource {
    SEAD_RTTI_OVERRIDE(ItemIconTexture, ksys::res::Resource)

public:
    ItemIconTexture();
    ~ItemIconTexture() override;

    void doCreate_(u8* buffer, u32 buffer_size, sead::Heap* heap) override;
    void onDestroy_() override;
    s32 getLoadDataAlignment() const override;
    bool m2_() override;

private:
    nn::ui2d::TextureInfo mTextureInfo;    // 0x38
    nn::g3d::ResFile* mResFile = nullptr;  // 0x50
    bool mIsLoaded = false;                // 0x58
};
KSYS_CHECK_SIZE_NX150(ItemIconTexture, 0x60);

}  // namespace uking::ui
