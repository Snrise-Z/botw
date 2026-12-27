#include "KingSystem/Event/evtEventResource.h"
#include <heap/seadHeap.h>

namespace ksys::evt {

void EventResource::formatInitStatus(sead::BufferedSafeString* out) const {
    out->copy("");
    if (mPendingLoads & (1 << 9))
        out->append("EventPack,");
    if (mPendingLoads & (1 << 0))
        out->append("Flowchart,");
    if (mPendingLoads & (1 << 1))
        out->append("Timeline,");
    if (mPendingLoads & (1 << 2))
        out->append("DemoData,");
    if (mPendingLoads & (1 << 3))
        out->append("Camera,");
    if (mPendingLoads & (1 << 4))
        out->append("ExtraModel,");
    if (mPendingLoads & (1 << 5))
        out->append("ExtraAS,");
    if (mPendingLoads & (1 << 6))
        out->append("XLink,");
    if (mPendingLoads & (1 << 7))
        out->append("Sound,");
    if (mPendingLoads & (1 << 8))
        out->append("Layout,");
}

void* eventFlowAlloc(size_t size, size_t alignment, void* userdata) {
    auto* heap = static_cast<sead::Heap*>(userdata);
    if (!heap)
        return nullptr;
    return heap->tryAlloc(size, static_cast<int>(alignment));
}

void eventFlowFree(void* ptr, void* userdata) {
    auto* heap = static_cast<sead::Heap*>(userdata);
    if (heap)
        heap->free(ptr);
}

}  // namespace ksys::evt
