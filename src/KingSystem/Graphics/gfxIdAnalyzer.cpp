#include "KingSystem/Graphics/gfxIdAnalyzer.h"

namespace ksys::gfx {

IdAnalyzer::IdAnalyzer() = default;

// NON_MATCHING: the original reuses a single stack slot for the temporary GPUMemAddrBase copies
// and schedules the loop body differently; the code is otherwise identical.
IdAnalyzer::~IdAnalyzer() {
    IdAnalyzerContext* context = mContexts;
    for (s32 i = mContextCount; i != 0; --i, ++context) {
        const agl::GPUMemAddrBase addr0(context->mTexture0.mImageAddr, 0);
        addr0.deleteGPUMemBlock();
        const agl::GPUMemAddrBase addr1(context->mTexture1.mImageAddr, 0);
        addr1.deleteGPUMemBlock();
        const agl::GPUMemAddrBase addr2(context->mTexture2.mImageAddr, 0);
        addr2.deleteGPUMemBlock();
        const agl::GPUMemAddrBase addr3(context->mTexture3.mImageAddr, 0);
        addr3.deleteGPUMemBlock();
        const agl::GPUMemAddrBase addr4(context->mTexture4.mImageAddr, 0);
        addr4.deleteGPUMemBlock();
        const agl::GPUMemAddrBase addr5(context->mTexture5.mImageAddr, 0);
        addr5.deleteGPUMemBlock();
    }

    delete[] mContexts;
    mContexts = nullptr;
    mContextCount = 0;
}

}  // namespace ksys::gfx
