#pragma once

#include <Havok/Common/Base/Memory/Allocator/hkMemoryAllocator.h>
#include <Havok/Common/Base/Memory/System/hkMemorySystem.h>

class hkFreeListMemorySystem : public hkMemorySystem {
public:
    hkFreeListMemorySystem(hkMemoryAllocator* frontEndAllocator, hkMemoryAllocator* largeAllocator,
                           hkMemoryAllocator* internalAllocator, int type);
    ~hkFreeListMemorySystem() override;

    virtual hkMemoryRouter* mainInit(const InitArgs& args, int type);
};
