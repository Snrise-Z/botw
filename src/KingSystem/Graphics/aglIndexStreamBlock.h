#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemBlock.h>
#include "KingSystem/Utils/Types.h"

namespace agl {

class IndexStream;

// The game pairs an index GPU memory block with the agl::IndexStream that references it. The
// pinned agl submodule has no such type, so it is declared here.
class IndexStreamBlock {
public:
    GPUMemBlock<unsigned int> mBlock;  // 0x00
    IndexStream* mStream;              // 0x38
};
KSYS_CHECK_SIZE_NX150(IndexStreamBlock, 0x40);

}  // namespace agl
