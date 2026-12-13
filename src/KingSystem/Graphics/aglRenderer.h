#pragma once

#include <basis/seadTypes.h>

namespace agl::lyr {

class Layer;

/// The rendering manager.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the layout and interface the decompiled callers need.
class Renderer {
public:
    static Renderer* instance() { return sInstance; }

    Layer* getLayer(u32 index) const { return mLayers[index < mNumLayers ? index : 0]; }

    bool removeLayer(Layer* layer);

private:
    u8 _0[0x40];
    u32 mNumLayers;  // 0x40
    u8 _44[0x4];
    Layer** mLayers;  // 0x48

    inline static Renderer* sInstance = nullptr;
};

}  // namespace agl::lyr
