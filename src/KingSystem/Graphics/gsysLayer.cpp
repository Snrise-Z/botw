#include "KingSystem/Graphics/gsysLayer.h"

#include <common/aglDrawContext.h>
#include <common/aglShaderEnum.h>

#include "KingSystem/Graphics/aglDrawMethod.h"

namespace gsys {

bool Layer::isForceInvisible() const {
    return (mRenderFlags >> 1) & 1;
}

void Layer::calcJobWeight() {}

void Layer::doInitialize(sead::Heap* heap) {}

void Layer::doCalc() {}

void Layer::doPreDraw(const agl::lyr::RenderInfo& info) const {}

void Layer::doPostDraw(const agl::lyr::RenderInfo& info) const {}

void Layer::postCalcCommandImpl() {
    mLayerTexture.freeDynamic_();
}

}  // namespace gsys
