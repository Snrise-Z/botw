#include <gsys/gsysParticleScene.h>

#include <basis/seadNew.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysEffectLensFlareMgr.h>
#include <gsys/gsysEffectLightMgr.h>
#include <gsys/gsysEffectModelDrawMgr.h>
#include <gsys/gsysEffectRadialBlurMgr.h>
#include <gsys/gsysModelScene.h>

namespace gsys {

ParticleScene::~ParticleScene() {
    delete mEffectLightMgr;
    delete mEffectLensFlareMgr;
    delete mEffectRadialBlurMgr;
    mDebugTexturePage.cleanUp();
}

// NON_MATCHING: only the register assignment and instruction scheduling differ. The heap and the
// new placement managers are assigned to opposite registers and the two writes of the debug texture
// page name are merged into one wider write. The logic is identical.
void ParticleScene::initialize(sead::Heap* heap, sead::Heap* hio_heap) {
    mEffectLightMgr = new (heap, 8) EffectLightMgr(heap);
    mEffectLensFlareMgr = new (heap, 8) EffectLensFlareMgr(heap);
    mEffectRadialBlurMgr = new (heap, 8) EffectRadialBlurMgr(heap);

    sead::SafeString name = "ParticleScene";
    mDebugTexturePage.setUp(mDebugTextureSize, name, hio_heap);
}

void ParticleScene::clearPlacementData() {
    mEffectLightMgr->clearPlacementData();
    mEffectLensFlareMgr->clearPlacementData();
    mEffectRadialBlurMgr->clearPlacementData();
    mScene->getEffectModelDrawMgr()->preCalc();
}

void ParticleScene::fixPlacementData() {
    mScene->getEffectModelDrawMgr()->postCalc();
}

}  // namespace gsys
