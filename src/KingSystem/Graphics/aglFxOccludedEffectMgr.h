#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglTextureData.h"

namespace agl::fx {

/// The manager that owns the occluded effects.
class OccludedEffectMgr {
public:
    /// One vertex of an occluded effect's volume mesh.
    // TODO: the vertex layout has not been decompiled yet.
    struct Vtx;

    /// The resource data shared by the occluded effects.
    class Resource {
    public:
        /// The texture and name of one occluded effect resource.
        class ResTexInfo {
        public:
            /* 0x000 */ TextureSampler mSampler;
            /* 0x170 */ TextureData mTextureData;
            /* 0x298 */ sead::FixedSafeString<256> mName{""};
        };
        KSYS_CHECK_SIZE_NX150(ResTexInfo, 0x3b0);

        /// Sets up the resource from the given binary and stores the given name.
        bool setupWithBinary(void* binary, const sead::SafeString& name);

    private:
        /* 0x000 */ sead::FixedSafeString<512> mName;
        /* 0x218 */ void* mBinary = nullptr;
        /* 0x220 */ s32 mNumTexInfo = 0;
        /* 0x228 */ sead::Buffer<ResTexInfo> mTexInfo;
        /* 0x238 */ void* mEmbeddedFile = nullptr;
        /* 0x240 */ sead::FixedSafeString<256> mAglofxName;
        /* 0x358 */ bool mHasEmbeddedAglofx = false;
    };
    KSYS_CHECK_SIZE_NX150(Resource, 0x360);

    /// Returns the Ofx instance with the given index, or nullptr if there is none.
    template <typename T>
    T* getOfx(int index);
};

}  // namespace agl::fx
