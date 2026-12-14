#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl::fx {

/// The manager that owns the occluded effects.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need.
class OccludedEffectMgr {
public:
    /// The resource data shared by the occluded effects.
    class Resource {
    public:
        /// The texture and name of one occluded effect resource.
        class ResTexInfo {
        public:
            /* 0x000 */ TextureSampler mSampler;
            /* 0x170 */ TextureData mTextureData;
            /* 0x298 */ sead::FixedSafeString<256> mName;
        };
        KSYS_CHECK_SIZE_NX150(ResTexInfo, 0x3b0);
    };

    /// Returns the Ofx instance with the given index, or nullptr if there is none.
    template <typename T>
    T* getOfx(int index);
};

}  // namespace agl::fx
