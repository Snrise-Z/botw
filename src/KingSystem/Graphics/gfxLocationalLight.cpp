#include "KingSystem/Graphics/gfxLocationalLight.h"

#include <cfloat>
#include <common/aglTextureData.h>
#include <driver/aglNVNtexture.h>
#include "KingSystem/Graphics/gfxLineLocationalLight.h"
#include "KingSystem/Graphics/gfxLocationalLightDepthCube.h"
#include "KingSystem/Graphics/gfxLocationalLightMgr.h"
#include "KingSystem/Graphics/gfxPointLocationalLight.h"

// The locational light classes are grouped in this translation unit; the base class destructor is
// inline in the header so that every derived class can inline it, as the original does.
namespace ksys::gfx {

PointLocationalLight::PointLocationalLight()
    : _5c(0), mUniformBlock(), mUboBufferSize(0), mUboBuffer(nullptr), _e8(0), _f0(0.0f), _f4(5.0f),
      _f8(0.0f), _fc(0.0f), _100(1.0f), _104(0.0f), _108(0.3f), _10c(0.0f), _110(1.0f), _114(1.0f),
      _118(0), mDepthCube(nullptr), _128(0) {}

// NON_MATCHING: the compiler sets up the UniformBlock destructor argument before the uniform
// buffer resets and uses a separate add for the base class sub-object pointer rather than a
// post-indexed store (instruction scheduling).
PointLocationalLight::~PointLocationalLight() {
    _128 = 0;

    if (mDepthCube != nullptr) {
        unregisterLocationalLight(&mMgr->getList(), mDepthCube);
        mDepthCube = nullptr;
    }

    delete[] mUboBuffer;
    mUboBuffer = nullptr;
    mUboBufferSize = 0;
}

LineLocationalLight::LineLocationalLight() = default;

LineLocationalLight::~LineLocationalLight() = default;

// NON_MATCHING: the float and bound-box constants are materialised and stored with different
// groupings (constant materialisation); the same values are written to the same offsets.
LocationalLightDepthCube::LocationalLightDepthCube()
    : mEnabled(true), mParams(0.0f, 0.0f, 0.0f, 0.0f), mIndexBuffer(), mNear(0.0f), mFar(20.0f),
      mBBox(), mMemAddr(), mTextureData(nullptr) {}

// NON_MATCHING: the agl::TextureData destructor is trivial in this repository, so the NVNtexture_
// it stores has to be destroyed explicitly before the texture data is freed.
LocationalLightDepthCube::~LocationalLightDepthCube() {
    if (auto* texture_data = mTextureData) {
        reinterpret_cast<TextureDataView*>(texture_data)->mTexture.~NVNtexture_();
        operator delete(texture_data);
        mTextureData = nullptr;
    }

    if (mMemAddr.isValid())
        mMemAddr.deleteGPUMemBlock();
}

}  // namespace ksys::gfx
