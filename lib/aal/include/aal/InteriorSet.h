#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

#include "aal/InteriorType.h"

namespace sead {
class Heap;
}

namespace aal {

class Interior;

/// A set of interiors that can be selected for an output device.
class InteriorSet : public sead::hostio::Node, public sead::PtrArrayImpl {
public:
    InteriorSet();
    virtual ~InteriorSet();

    /// Creates and adds an interior of every type in @a interiors.
    void initialize(const sead::Buffer<InteriorType>& interiors, sead::Heap* heap);
    /// Sets the size of every interior in the set.
    void setInteriorSize(f32 size);

    /// Number of interiors in the set.
    s32 getNumOfInterior() const;
    /// Returns the interior at @p index (clamped to the valid range).
    Interior* getInterior(s32 index) const;

private:
    s32 mDefaultIndex;  // 0x18
};
KSYS_CHECK_SIZE_NX150(InteriorSet, 0x20);

}  // namespace aal
