#pragma once

#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A picture (album/photo) resource. It decodes the JPEG it was loaded from into one of its two
/// texture slots. Only the parts needed by ksys::res::EntryFactory and uiPictureLoader have been
/// decompiled so far.
class PictureResource : public ksys::res::Resource {
    SEAD_RTTI_OVERRIDE(PictureResource, ksys::res::Resource)

public:
    PictureResource();
    ~PictureResource() override;

    s32 getLoadDataAlignment() const override { return 0x2000; }

    /// Decodes the loaded JPEG into texture slot 0.
    bool decodeJpegToTexture(s32 decode_param);
    /// Decodes the loaded JPEG into texture slot 1.
    bool decodeJpegToTextureSlot1(s32 decode_param);
    void releaseTextureSlot0();
    void releaseTextureSlot1();
    /// Clears the texture binding references held by both texture slots.
    void clearTextureRefs();

    bool hasTextureSlot0() const { return mHasTextureSlot0; }
    bool hasTextureSlot1() const { return mHasTextureSlot1; }
    nn::ui2d::TextureInfo* getTextureSlot0() { return &mTextureSlot0; }
    nn::ui2d::TextureInfo* getTextureSlot1() { return &mTextureSlot1; }

private:
    bool mHasTextureSlot0 = false;        // 0x38
    bool mHasTextureSlot1 = false;        // 0x39
    u8 _3a[6];                            // 0x3a
    nn::ui2d::TextureInfo mTextureSlot0;  // 0x40
    nn::ui2d::TextureInfo mTextureSlot1;  // 0x58
    u8 _70[0x10];                         // 0x70
};
KSYS_CHECK_SIZE_NX150(PictureResource, 0x80);

}  // namespace uking::ui
