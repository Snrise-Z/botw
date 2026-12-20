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

/// A texture together with the sampler state the GPU reads it with. The class is declared in the
/// game tree but its code belongs to the agl library.
class TextureSampler {
public:
    TextureSampler();
    TextureSampler(const TextureData& texture_data);
    ~TextureSampler() = default;

    /// Copies the whole sampler state. The destination keeps every sampler state flag set so that
    /// its GPU sampler is rebuilt from the copied state.
    TextureSampler& operator=(const TextureSampler& other) {
        mSampler = other.mSampler;
        mTextureData = other.mTextureData;
        mSamplerObject = other.mSamplerObject;
        mCompSel = other.mCompSel;
        mDirtyFlags = 0x7fffffff;
        mCompSelDirty = other.mCompSelDirty;
        mDebugLabel = other.mDebugLabel;
        return *this;
    }

    void applyTextureData(const TextureData& texture_data);

    /// Binds the sampler and its texture to the given location. Returns false if the location
    /// does not name a sampler in the shader.
    bool activate(agl::DrawContext* draw_context, const agl::ShaderLocation& location, int index,
                  bool a) const;

    /// Releases the GPU memory block backing the texture.
    void deleteGPUMemBlock() { mTextureData.deleteGPUMemBlock(); }

    /// The texture this sampler reads. Used to copy the default sampler's texture data into a
    /// texture that has no dynamic texture allocated.
    const TextureData& getTextureData() const { return mTextureData; }

    /// The registered sampler id the GPU reads the sampler state from.
    s32 getSamplerId() const { return mSampler.getSamplerId(); }

private:
    mutable driver::NVNsampler_ mSampler;  // 0x000
    mutable TextureData mTextureData;      // 0x010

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

    /// Drops the component selection of the sampler, so the channels of the texture it reads are
    /// sampled directly again.
    void setCompSelDefault() {
        mCompSelDirty &= ~2;
        setDirtyFlag(1);
    }

    /// Marks the texture view of the sampler dirty, so it is rebuilt with the component selection
    /// of the sampler.
    void markCompSelDirty() {
        mCompSelDirty |= 2;
        setDirtyFlag(1);
    }

private:
    /// Bit 5 of mCompSelDirty, see isCubeMapMode().
    static constexpr u8 cCompSelDirtyCubeMap = 0x20;

    detail::CompSel mCompSel;               // 0x15c
    mutable sead::Atomic<u32> mDirtyFlags;  // 0x160
    mutable u8 mCompSelDirty;               // 0x164
    const char* mDebugLabel;                // 0x168

    /// Rebuilds the GPU sampler and texture state selected by the dirty flags. Called with the
    /// flags that were pending when the update started.
    void initRegs_(u32 flags) const;

public:
    void setDirtyFlag(u32 flag) { mDirtyFlags.fetchOr(flag); }

    /// Marks the sampler comparison state as changed; the compare mode is picked up when the
    /// sampler is rebuilt.
    void markCompareDirty() { mCompSelDirty |= 4; }

    /// A sampler state flag the cube map filters copy from the sampler they read and switch on the
    /// samplers they render through. It is bit 5 of the component select dirty flags, which
    /// initRegs_() does not read, so what the original library does with it is not known.
    bool isCubeMapMode() const { return (mCompSelDirty & cCompSelDirtyCubeMap) != 0; }
    void setCubeMapMode(bool enable) {
        // The flag is set and cleared with two independent checks, like the original does.
        if (enable)
            mCompSelDirty |= cCompSelDirtyCubeMap;
        if (!enable)
            mCompSelDirty &= ~cCompSelDirtyCubeMap;
    }

    /// Applies any pending sampler state, waiting for a concurrent update to finish first.
    void update() const {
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
