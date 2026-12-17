#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One entry of the location list that is built from "Map/MainField/Location.mubin".
/// A not yet decompiled class derives from it and overrides both of its virtual functions.
class LocationInfo {
    SEAD_RTTI_BASE(LocationInfo)

public:
    LocationInfo() = default;

    /// Clears the entry so that it can be reused. The original re-initialises the entry in place.
    virtual void reset();
    /// Frees the entry's storage; the original's implementation is a bare call to operator
    /// delete, as the entry's destructor is trivial.
    virtual void destroy() { operator delete(this); }

    /// While the entry sits on the free list its first word holds the link instead of the
    /// vtable pointer.
    LocationInfo* nextFree() const { return *reinterpret_cast<LocationInfo* const*>(this); }
    void setNextFree(LocationInfo* next) { *reinterpret_cast<LocationInfo**>(this) = next; }

    /// The level at which the location's name is shown on the map.
    s32 mShowLevel = -1;  // 0x08
    s32 mType = -1;       // 0x0c
    /// Message id of the location's name.
    const char* mMessageId = nullptr;               // 0x10
    sead::Vector3f mTranslation{0.0f, 0.0f, 0.0f};  // 0x18
    sead::ListNode mListNode;                       // 0x28
};
KSYS_CHECK_SIZE_NX150(LocationInfo, 0x38);

}  // namespace uking::ui
