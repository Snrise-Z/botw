#pragma once

#include <basis/seadTypes.h>
#include <driver/aglNVNsampler.h>
#include <thread/seadAtomic.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>

#include "KingSystem/Utils/Types.h"
#include "common/aglTextureData.h"
#include "detail/aglCompSel.h"
#include "detail/aglSamplerObject.h"

namespace agl {

class DrawContext;
class ShaderLocation;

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

    /// Binds the sampler and its texture to the given location.
    void activate(agl::DrawContext* draw_context, const agl::ShaderLocation& location, int index,
                  bool a) const;

    /// Releases the GPU memory block backing the texture.
    void deleteGPUMemBlock() { mTextureData.deleteGPUMemBlock(); }

private:
    driver::NVNsampler_ mSampler;  // 0x000
    TextureData mTextureData;      // 0x010

public:
    /// The sampler state; FlareFilter::Tex::refer adjusts the filters when it refers a texture.
    detail::SamplerObject mSamplerObject;  // 0x138

    /// Selects which source component each output channel samples and marks the sampler dirty.
    void setCompSel(TextureCompSel comp_sel0, TextureCompSel comp_sel1, TextureCompSel comp_sel2,
                    TextureCompSel comp_sel3) {
        mCompSel.mCompSel0 = static_cast<u8>(comp_sel0);
        mCompSel.mCompSel1 = static_cast<u8>(comp_sel1);
        mCompSel.mCompSel2 = static_cast<u8>(comp_sel2);
        mCompSel.mCompSel3 = static_cast<u8>(comp_sel3);
        mCompSelDirty |= 2;
        setDirtyFlag(1);
    }

private:
    detail::CompSel mCompSel;       // 0x15c
    sead::Atomic<u32> mDirtyFlags;  // 0x160
    u8 mCompSelDirty;               // 0x164
    const char* mDebugLabel;        // 0x168

    void initRegs_(u32 flags) const;

public:
    void setDirtyFlag(u32 flag) { mDirtyFlags.fetchOr(flag); }

    void markCompSelDirty() { mCompSelDirty |= 4; }

    /// Applies any pending sampler state, waiting for a concurrent update to finish first.
    void update() {
        const u32 flags = mDirtyFlags.fetchOr(0x80000000);
        if (flags & 0x7fffffff) {
            if (flags & 0x80000000) {
                while (mDirtyFlags.load() & 0x80000000)
                    sead::Thread::sleep(sead::TickSpan::makeFromMicroSeconds(1));
            } else {
                initRegs_(flags);
            }
        }

        mDirtyFlags.exchange(0);
    }
};

KSYS_CHECK_SIZE_NX150(TextureSampler, 0x170);

}  // namespace agl
