#pragma once

#include <prim/seadSafeString.h>

namespace uking::event {

/// Returns the name of the currently active event, or an empty string if no event is running.
const sead::SafeString& getActiveEventName();

}  // namespace uking::event
