#pragma once

#include <basis/seadTypes.h>

namespace sead::hostio {

class PropertyEvent;

/// Listener interface used by agl::utl::IParameterIO to report file I/O results.
///
/// sead's own hostio listener classes are only defined in debug builds, so this mirrors the
/// interface that the parameter IO calls.
class EventListener {
public:
    virtual void onFileIOEvent(const PropertyEvent* event) = 0;
};

}  // namespace sead::hostio
