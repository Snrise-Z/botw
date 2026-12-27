#pragma once

#include <basis/seadTypes.h>
#include <evfl/EvflAllocator.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtDemoInfo.h"
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class DemoASLoader;
class TempResourceLoader;
}  // namespace ksys::res

namespace ksys::evt {

class ActorBindings;
class CameraSystem;
class EventBgmInfo;
class EventXlinkInfo;

// TODO
class EventResource {
public:
    explicit EventResource(sead::Heap* heap);
    virtual ~EventResource();

    ActorBindings* getBindings() const { return mBindings; }
    const DemoInfo& getDemoInfo() const { return mDemoInfo; }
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
    /// Lists the resources still pending at the last load check.
    void formatInitStatus(sead::BufferedSafeString* out) const;

private:
    friend class Event;

    u8 _08[0x18 - 0x08];                    // 0x08
    ActorBindings* mBindings = nullptr;     // 0x18
    DemoInfo mDemoInfo;                     // 0x20
    res::Handle mDemoHandle;                // 0xc0
    sead::FixedSafeString<32> mDemoName;    // 0x110
    CameraSystem* mCameraSystem = nullptr;  // 0x148

    sead::Heap* mHeap;                                    // 0x150
    res::ResDerived mExtraModelHandle;                    // 0x158
    res::DemoASLoader* mDemoASLoader = nullptr;           // 0x1a8
    res::ModelResource* mExtraModel = nullptr;            // 0x1b0
    EventXlinkInfo* mXlinkInfo = nullptr;                 // 0x1b8
    EventBgmInfo* mEventBgmInfo = nullptr;                // 0x1c0
    res::TempResourceLoader* mEventPackLoader = nullptr;  // 0x1c8
    u16 mPendingLoads = 0;                                // 0x1d0
    bool mLayoutRequested = false;                        // 0x1d2
    bool mExtraModelParseComplete = false;                // 0x1d3
    /// Borrowed from mEventPackLoader while loading the event resources.
    res::Handle* mEventPack = nullptr;  // 0x1d8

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
