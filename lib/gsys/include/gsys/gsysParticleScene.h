#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

class EffectLightMgr;
class EffectLensFlareMgr;
class EffectRadialBlurMgr;
class ModelScene;

/// A particle scene: the placement data of every effect category that belongs to one scene.
class ParticleScene {
public:
    explicit ParticleScene(u32 debug_texture_size) : mDebugTextureSize(debug_texture_size) {}
    ~ParticleScene();

    void initialize(sead::Heap* heap, sead::Heap* hio_heap);

    /// Forgets every placement that was registered so far.
    void clearPlacementData();

    /// Applies the registered placements to the effect model draw manager.
    void fixPlacementData();

private:
    /* 0x000 */ agl::utl::DebugTexturePage mDebugTexturePage;
    /* 0x240 */ u32 mDebugTextureSize;
    /* 0x244 */ u8 _244[0x348 - 0x244];
    /* 0x348 */ EffectLightMgr* mEffectLightMgr;
    /* 0x350 */ EffectLensFlareMgr* mEffectLensFlareMgr;
    /* 0x358 */ EffectRadialBlurMgr* mEffectRadialBlurMgr;
    /* 0x360 */ ModelScene* mScene;
};
KSYS_CHECK_SIZE_NX150(ParticleScene, 0x368);

}  // namespace gsys
