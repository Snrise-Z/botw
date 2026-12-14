#pragma once

#include <basis/seadTypes.h>
#include <driver/aglNVNsampler.h>
#include <driver/aglNVNtexture.h>
#include "KingSystem/Utils/Types.h"

namespace agl {

class TextureData;

/// A texture and its sampler.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class TextureSampler {
public:
    TextureSampler();
    TextureSampler(const TextureData& texture_data);
    ~TextureSampler() = default;

    void applyTextureData(const TextureData& texture_data);

private:
    driver::NVNsampler_ mSampler;  // 0x00
    u8 _10[0x68 - 0x10];           // 0x10
    driver::NVNtexture_ mTexture;  // 0x68
    u8 _130[0x170 - 0x130];        // 0x130
};

KSYS_CHECK_SIZE_NX150(TextureSampler, 0x170);

}  // namespace agl
