#pragma once

#include <basis/seadTypes.h>
#include <evfl/EvflAllocator.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {

class ActorBindings;
class CameraSystem;

// TODO
class EventResource {
public:
    explicit EventResource(sead::Heap* heap);
    virtual ~EventResource();

    ActorBindings* getBindings() const { return mBindings; }
    CameraSystem* getCameraSystem() const { return mCameraSystem; }

    /// Initializes a timeline resource for the event flow with the given name.
    void initTimeline(const sead::SafeString& name);
    /// Initializes a flowchart resource for the event flow with the given name and entry point.
    void initFlowchart(const sead::SafeString& name, const sead::SafeString& entry_point);

    /// Loads the resource.
    bool load(bool arg);
    /// Processes the asynchronous resource load.
    bool processResourceLoad(bool arg);
    /// @return whether the camera, models and xlink2 resources are ready.
    bool areCameraAndModelAndXlinkReady();

private:
    friend class Event;

    u8 _08[0x18 - 0x08];                    // 0x08
    ActorBindings* mBindings = nullptr;     // 0x18
    u8 _20[0x148 - 0x20];                   // 0x20
    CameraSystem* mCameraSystem = nullptr;  // 0x148
    u8 _150[0x1e0 - 0x150];                 // 0x150

public:
    u32 mFlags;  // 0x1e0

private:
    u8 _1e4[0x208 - 0x1e4];  // 0x1e4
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
