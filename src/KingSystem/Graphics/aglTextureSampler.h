#pragma once

#include <basis/seadTypes.h>
#include <driver/aglNVNsampler.h>
#include <thread/seadAtomic.h>

#include "KingSystem/Utils/Types.h"
#include "common/aglTextureData.h"
#include "detail/aglCompSel.h"
#include "detail/aglSamplerObject.h"

namespace agl {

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
    driver::NVNsampler_ mSampler;  // 0x000
    TextureData mTextureData;      // 0x010

public:
    /// The sampler state; FlareFilter::Tex::refer adjusts the filters when it refers a texture.
    detail::SamplerObject mSamplerObject;  // 0x138

private:
    detail::CompSel mCompSel;       // 0x15c
    sead::Atomic<u32> mDirtyFlags;  // 0x160
    u8 _164;                        // 0x164
    const char* mDebugLabel;        // 0x168

public:
    void setDirtyFlag(u32 flag) { mDirtyFlags.fetchOr(flag); }
};

KSYS_CHECK_SIZE_NX150(TextureSampler, 0x170);

}  // namespace agl
