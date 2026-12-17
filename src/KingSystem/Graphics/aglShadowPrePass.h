#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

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
    class View {
    private:
        u8 _0000[0x16f8];  // 0x0000
    public:
        agl::TextureSampler mSampler;  // 0x16f8
    private:
        u8 _1868[0x1898 - 0x1868];  // 0x1868
    };
    KSYS_CHECK_SIZE_NX150(View, 0x1898);

    ShadowPrePass();
    void initialize(int cascade_num, sead::Heap* heap);

    /// The data of @a view_index; views past the end use the first entry.
    const View& getView(s32 view_index) const {
        return static_cast<u32>(view_index) < static_cast<u32>(mViews.size()) ?
                   *mViews.unsafeGet(view_index) :
                   mViews.front();
    }

private:
    u8 _000[0x1d8];             // 0x000
    sead::Buffer<View> mViews;  // 0x1d8
    u8 _1e8[0x7f8 - 0x1e8];     // 0x1e8
};

KSYS_CHECK_SIZE_NX150(ShadowPrePass, 0x7f8);

}  // namespace agl::sdw
