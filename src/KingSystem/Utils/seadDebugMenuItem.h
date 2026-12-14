#pragma once

#include <container/seadListImpl.h>

#include "KingSystem/Utils/seadDebugMenuItemBase.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

/// An entry of a debug menu page, as stored in the page's list of items.
class DebugMenuItem : public DebugMenuItemBase, public sead::ListNode {
public:
    DebugMenuItem();
    ~DebugMenuItem() override = default;
};

}  // namespace sead
