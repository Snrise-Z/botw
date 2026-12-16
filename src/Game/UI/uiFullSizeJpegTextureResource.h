#pragma once

#include "Game/UI/uiJpegTextureResource.h"

namespace uking::ui {

/// A JPEG resource that decodes at the full texture size. It adds no members of its own.
class FullSizeJpegTextureResource : public JpegTextureResource {
    SEAD_RTTI_OVERRIDE(FullSizeJpegTextureResource, JpegTextureResource)

public:
    FullSizeJpegTextureResource() = default;
    ~FullSizeJpegTextureResource() override = default;
};
KSYS_CHECK_SIZE_NX150(FullSizeJpegTextureResource, 0x80);

}  // namespace uking::ui
