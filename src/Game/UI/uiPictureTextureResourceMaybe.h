#pragma once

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

/// A texture resource used by the picture (album/photo) loader.
class PictureTextureResourceMaybe : public ksys::res::Resource {
    SEAD_RTTI_OVERRIDE(PictureTextureResourceMaybe, ksys::res::Resource)

public:
    PictureTextureResourceMaybe();
    ~PictureTextureResourceMaybe() override;

    void doCreate_(u8* buffer, u32 buffer_size, sead::Heap* heap) override;
    void onDestroy_() override;
    s32 getLoadDataAlignment() const override { return 0x2000; }
    bool m2_() override;

    nn::ui2d::TextureInfo* getTextureInfo() { return &mTextureInfo; }

private:
    nn::ui2d::TextureInfo mTextureInfo;    // 0x38
    nn::g3d::ResFile* mResFile = nullptr;  // 0x50
    bool mCreated = false;                 // 0x58
};
KSYS_CHECK_SIZE_NX150(PictureTextureResourceMaybe, 0x60);

}  // namespace uking::ui
