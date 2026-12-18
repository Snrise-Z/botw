#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "detail/aglUniformBlock.h"

namespace sead {
class Heap;
}

namespace agl::sdw {

/// The shadow pre-pass buffer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class ShadowPrePass {
public:
    /// The data one view's shadow pre-pass draws with.
    class Context {
    public:
        Context();
        ~Context();

    private:
        agl::UniformBlock mUniformBlock;       // 0x000
        agl::TextureSampler mSampler0;         // 0x078
        agl::TextureSampler mSampler1;         // 0x1e8
        agl::TextureSampler mSampler2;         // 0x358
        agl::TextureSampler mSampler3;         // 0x4c8
        u8 _638[0x8];                          // 0x638
        agl::RenderBuffer mRenderBuffer0;      // 0x640
        agl::RenderTargetColor mTargetColor0;  // 0x6a8
        agl::TextureSampler mSampler4;         // 0x820
        u8 _990[0x8];                          // 0x990
        agl::RenderBuffer mRenderBuffer1;      // 0x998
        agl::RenderTargetColor mTargetColor1;  // 0xa00
        agl::RenderTargetDepth mTargetDepth0;  // 0xb78
        agl::TextureSampler mSampler5;         // 0xcf0
        agl::TextureSampler mSampler6;         // 0xe60
        u8 _fd0[0x10];                         // 0xfd0
        agl::RenderBuffer mRenderBuffer2;      // 0xfe0
        agl::RenderBuffer mRenderBuffer3;      // 0x1048
        agl::RenderTargetColor mTargetColor2;  // 0x10b0
        agl::RenderTargetColor mTargetColor3;  // 0x1228
        agl::RenderBuffer mRenderBuffer4;      // 0x13a0
        agl::RenderTargetColor mTargetColor4;  // 0x1408
        agl::RenderTargetDepth mTargetDepth1;  // 0x1580

    public:
        agl::TextureSampler mSampler;  // 0x16f8

    private:
        u8 _1868[0x1898 - 0x1868];  // 0x1868
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x1898);

    ShadowPrePass();
    void initialize(int cascade_num, sead::Heap* heap);

    /// The resolution mode of the shadow pre-pass; 1 draws it at half resolution.
    s32 getResolutionMode() const { return mResolutionMode; }

    /// The data of @a view_index; views past the end use the first entry.
    const Context& getView(s32 view_index) const {
        return static_cast<u32>(view_index) < static_cast<u32>(mViews.size()) ?
                   *mViews.unsafeGet(view_index) :
                   mViews.front();
    }

private:
    u8 _000[0x1d8];                // 0x000
    sead::Buffer<Context> mViews;  // 0x1d8
    u8 _1e8[0x498 - 0x1e8];        // 0x1e8
    s32 mResolutionMode;           // 0x498
    u8 _49c[0x7f8 - 0x49c];        // 0x49c
};

KSYS_CHECK_SIZE_NX150(ShadowPrePass, 0x7f8);

}  // namespace agl::sdw
