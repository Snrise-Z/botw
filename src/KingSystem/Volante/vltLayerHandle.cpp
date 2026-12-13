#include "KingSystem/Volante/vltLayerHandle.h"

#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Graphics/gsysLayer3D.h"

namespace ksys::vlt {

LayerHandle::LayerHandle() {}

LayerHandle::~LayerHandle() {
    agl::lyr::Renderer::instance()->removeLayer(mLayer3D);

    if (mRequest) {
        mRequest->detach();
        mRequest = nullptr;
    }
}

void LayerHandle::setRequest(LayerRequest* request) {
    mRequest = request;
}

}  // namespace ksys::vlt
