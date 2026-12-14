#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead::hostio {

class Reflexible;

/// Minimal definition of sead::hostio::PropertyEvent.
///
/// The full class is not part of the decompiled sead sources yet; only the fields read by the
/// decompiled code are modelled here.
class PropertyEvent {
public:
    u32 mFlags;        // 0x0, event type/flag
    void* mProperty;   // 0x8, pointer to the property being edited, or an event id
    SafeString mName;  // 0x10
};

/// Listener interface used by agl::utl::IParameterIO to report file I/O results.
///
/// sead's own hostio listener classes are only defined in debug builds, so this mirrors the
/// interface that the parameter IO calls.
class EventListener {
public:
    virtual void onFileIOEvent(const PropertyEvent* event) = 0;
};

}  // namespace sead::hostio
