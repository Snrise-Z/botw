#include "KingSystem/Graphics/gsysCopyLayerTexture.h"

namespace gsys {

CopyLayerTexture::CopyLayerTexture() {}

CopyLayerTexture::~CopyLayerTexture() {
    if (mGPUMemAddr.isValid())
        mGPUMemAddr.deleteGPUMemBlock();
}

void CopyLayerTexture::setLayer(Layer* layer) {
    if (mLayer == layer)
        return;

    if (mLayer)
        mLayer->mCopyLayerTexture = nullptr;

    if (layer) {
        if (layer->mCopyLayerTexture)
            layer->mCopyLayerTexture->mLayer = nullptr;
        layer->mCopyLayerTexture = this;
    }

    mLayer = layer;
}

// NON_MATCHING: the original copies the device posture and depth range as one 8-byte chunk
// followed by the remaining depth range value; ours copies the three values separately.
void CopyLayerTexture::adjustTrimViewportToLayer() {
    if (mLayer)
        mTrimViewport = mLayer->mViewport;
}

}  // namespace gsys
