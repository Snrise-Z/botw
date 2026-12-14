#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/Utils/seadDebugMenuPageBase.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

/// A debug menu page holding entries of type T.
template <typename T>
class DebugMenuPage : public DebugMenuPageBase {
public:
    T* addItem(s32 index, s32 value, const SafeStringBase<char>& name, s32 arg);
};

}  // namespace sead
