#include "KingSystem/Graphics/gfxDepthAnalyzer.h"

namespace ksys::gfx {

DepthAnalyzer::DepthAnalyzer() = default;

DepthAnalyzer::Unit::TextureSet::~TextureSet() = default;

// NON_MATCHING: lib/agl stores agl::RenderTargetColor's agl::TextureData NVNtexture_ in untyped
// padding and treats the class as trivially destructible, so the two RenderTargetColor destructor
// calls the original makes are not emitted here. The remaining differences are register allocation
// and instruction scheduling only.
DepthAnalyzer::~DepthAnalyzer() {
    mBuffer.freeBuffer();

    Unit* unit = mUnits;
    for (s32 i = mNumUnits; i != 0; --i, ++unit)
        unit->mBuffer.freeBuffer();

    delete[] mUnits;
    mUnits = nullptr;
    mNumUnits = 0;
}

}  // namespace ksys::gfx
