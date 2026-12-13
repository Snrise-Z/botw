#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}

namespace uking::ui {

/// Holds one texture per CPU core so that resource loading can happen per core.
class PerCoreTextureData {
public:
    PerCoreTextureData();
    virtual ~PerCoreTextureData();

    agl::TextureData* getForCurrentCore();

private:
    agl::TextureData* mTextures[3];  // 0x08
};
KSYS_CHECK_SIZE_NX150(PerCoreTextureData, 0x20);

}  // namespace uking::ui
