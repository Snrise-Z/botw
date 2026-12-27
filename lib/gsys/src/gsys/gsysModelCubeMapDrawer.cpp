#include "gsys/gsysModelCubeMapDrawer.h"

namespace gsys {

ModelCubeMapDrawer::CreateArg::CreateArg()
    : mModelResource(nullptr), mMaxModelNum(0x400), mMaxRenderUnitNum(0x1000) {}

ModelCubeMapDrawer::CreateArg::~CreateArg() = default;

void ModelCubeMapDrawer::update() {
    for (auto& queue : mRenderQueues)
        queue.sort();
}

}  // namespace gsys
