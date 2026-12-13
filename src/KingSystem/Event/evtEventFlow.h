#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::evt {

class EventResource;

/// Event flow resource.
///
/// Only the parts needed by getCurrentEventForReport() are modelled so far: unlike Event,
/// EventFlow is not polymorphic, but its event name and entry point name live at the same
/// offsets.
class EventFlow {
public:
    EventFlow();

    void unload(bool unload_resources);

    EventResource* getResource() const { return mResource; }

    const sead::FixedSafeString<64>& getEventName() const { return mName; }
    const sead::FixedSafeString<128>& getEntryPointName() const { return mEntryPointName; }

private:
    EventResource* mResource = nullptr;          // 0x00
    u8 _08[0x10 - 0x08];                         // 0x08
    sead::FixedSafeString<64> mName;             // 0x10
    sead::FixedSafeString<128> mEntryPointName;  // 0x68
};

}  // namespace ksys::evt
