#include "KingSystem/Graphics/gfxDepthAnalyzer.h"

namespace ksys::gfx {

DepthAnalyzer::DepthAnalyzer() = default;

DepthAnalyzer::Unit::TextureSet::~TextureSet() = default;

// NON_MATCHING: the original reaches the colour targets' textures through the 8-byte
// agl::RenderTargetColor destructor thunk; the explicitly modelled agl::driver::NVNtexture_
// members are released directly by ~Unit instead. The effect is the same; the remaining
// differences are register allocation and instruction scheduling only.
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
