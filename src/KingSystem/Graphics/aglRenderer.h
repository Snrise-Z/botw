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

    /// Returns the layer at `index`, or the first layer if `index` is out of range.
    Layer* getLayer(u32 index) const { return mLayers[index < mNumLayers ? index : 0]; }

    /// Returns the layer at `index` that is rendered into a separate frame buffer, or the first
    /// such layer if `index` is out of range.
    Layer* getRenderLayer(u32 index) const {
        return mRenderLayers[index < mNumRenderLayers ? index : 0];
    }

    bool removeLayer(Layer* layer);

private:
    // 0x00: not decompiled yet.
    u8 _0[0x30];

    u32 mNumRenderLayers;   // 0x30
    u8 _34[0x4];
    Layer** mRenderLayers;  // 0x38

    u32 mNumLayers;  // 0x40
    u8 _44[0x4];
    Layer** mLayers;  // 0x48

    inline static Renderer* sInstance = nullptr;
};

}  // namespace agl::lyr
