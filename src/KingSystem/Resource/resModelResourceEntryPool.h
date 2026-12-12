#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {

class ModelResourceEntryPool {
public:
    struct InitArg {
        s32 count;
        sead::Heap* heap;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x10);
};

void initModelResourceEntryPool(const ModelResourceEntryPool::InitArg& arg);

}  // namespace ksys::res
