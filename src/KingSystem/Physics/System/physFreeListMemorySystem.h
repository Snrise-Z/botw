#pragma once

#include <Havok/Common/Base/Memory/System/FreeList/hkFreeListMemorySystem.h>
#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class FreeListMemorySystem : public hkFreeListMemorySystem {
public:
    FreeListMemorySystem(hkMemoryAllocator* frontEndAllocator, hkMemoryAllocator* largeAllocator,
                         hkMemoryAllocator* internalAllocator, int type);
    ~FreeListMemorySystem() override;

private:
    u8 _88[0x7998 - sizeof(hkFreeListMemorySystem)];
};
KSYS_CHECK_SIZE_NX150(FreeListMemorySystem, 0x7998);

}  // namespace ksys::phys
