#pragma once

#include <container/seadBuffer.h>
#include <driver/aglNVNtexture.h>
#include <math/seadBoundBox.h>
#include "KingSystem/Graphics/aglGPUMemAddrBase.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}

namespace ksys::gfx {

/// A cube map used to render the shadows of a point light.
class LocationalLightDepthCube {
public:
    LocationalLightDepthCube();
    virtual ~LocationalLightDepthCube();

private:
    /// A view of the agl::TextureData allocated by the depth cube.
    ///
    /// lib/agl models the NVNtexture_ that agl::TextureData stores at 0x58 as untyped padding and
    /// treats the class as trivially destructible, so the texture is declared here to let the
    /// depth cube destroy it.
    struct TextureDataView {
        u8 _0[0x58];                        // 0x00
        agl::driver::NVNtexture_ mTexture;  // 0x58
    };
    KSYS_CHECK_SIZE_NX150(TextureDataView, 0x120);

    bool mEnabled;                   // 0x08
    sead::Vector4f mParams;          // 0x0c (unused by the decompiled functions; default zero)
    u32 _1c;                         // 0x1c (padding)
    sead::Buffer<u32> mIndexBuffer;  // 0x20
    f32 mNear;                       // 0x30
    f32 mFar;                        // 0x34
    sead::BoundBox3f mBBox;          // 0x38
    agl::GPUMemAddrBase mMemAddr;    // 0x50
    agl::TextureData* mTextureData;  // 0x68
    agl::TextureSampler mSampler;    // 0x70
};
KSYS_CHECK_SIZE_NX150(LocationalLightDepthCube, 0x1e0);

}  // namespace ksys::gfx
