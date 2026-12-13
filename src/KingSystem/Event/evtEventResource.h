#pragma once

#include <basis/seadTypes.h>
#include <evfl/EvflAllocator.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::evt {

class ActorBindings;

// TODO
class EventResource {
public:
    explicit EventResource(sead::Heap* heap);
    virtual ~EventResource();

    ActorBindings* getBindings() const { return mBindings; }

private:
    friend class Event;

    u8 _08[0x10];                        // 0x08
    ActorBindings* mBindings = nullptr;  // 0x18
    u8 _20[0x1e1 - 0x20];                // 0x20
    u8 _1e1 = 0;                         // 0x1e1
    u8 _1e2[0x208 - 0x1e2];              // 0x1e2
};
KSYS_CHECK_SIZE_NX150(EventResource, 0x208);

void* eventFlowAlloc(size_t size, size_t alignment, void* userdata);
void eventFlowFree(void* ptr, void* userdata);

inline evfl::AllocateArg makeEvflAllocateArg(sead::Heap* heap) {
    evfl::AllocateArg arg{};
    arg.alloc = eventFlowAlloc;
    arg.free = eventFlowFree;
    arg.alloc_userdata = heap;
    arg.free_userdata = heap;
    return arg;
}

}  // namespace ksys::evt
