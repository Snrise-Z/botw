#include "aal/DebugDrawUtil.h"

#include <gfx/seadPrimitiveRenderer.h>
#include <math/seadMatrix.h>

namespace aal {

void DebugDrawUtil::initializePrimitiveDrawer(sead::PrimitiveDrawer* drawer,
                                              const sead::Camera& camera,
                                              const sead::Projection& projection) {
    drawer->setCamera(&camera);
    drawer->setProjection(&projection);
    drawer->setModelMatrix(&sead::Matrix34f::ident);
}

}  // namespace aal
