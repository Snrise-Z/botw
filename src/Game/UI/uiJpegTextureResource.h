#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}

namespace uking::ui {

/// A resource that decodes the JPEG it was loaded from into one of its two texture slots.
/// Only the parts needed by ksys::res::EntryFactory have been decompiled so far.
class JpegTextureResource : public ksys::res::Resource {
    SEAD_RTTI_OVERRIDE(JpegTextureResource, ksys::res::Resource)

public:
    JpegTextureResource();
    ~JpegTextureResource() override;

    s32 getLoadDataAlignment() const override { return 0x2000; }

private:
    nn::ui2d::TextureInfo mTextureInfo0;        // 0x38
    bool mIsLoaded = false;                     // 0x50
    nn::ui2d::TextureInfo mTextureInfo1;        // 0x58
    agl::TextureData* mTextureData0 = nullptr;  // 0x70
    agl::TextureData* mTextureData1 = nullptr;  // 0x78
};
KSYS_CHECK_SIZE_NX150(JpegTextureResource, 0x80);

/// A JPEG resource that decodes at the full texture size. It adds no members of its own.
class FullSizeJpegTextureResource : public JpegTextureResource {
    SEAD_RTTI_OVERRIDE(FullSizeJpegTextureResource, JpegTextureResource)

public:
    FullSizeJpegTextureResource() = default;
    ~FullSizeJpegTextureResource() override = default;
};
KSYS_CHECK_SIZE_NX150(FullSizeJpegTextureResource, 0x80);

}  // namespace uking::ui
