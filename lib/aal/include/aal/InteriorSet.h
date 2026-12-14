#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

#include "aal/InteriorType.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Interior;

/// Holds the interiors of one output configuration and lets the sound engine pick one.
class InteriorSet : public sead::hostio::Node {
public:
    InteriorSet();
    virtual ~InteriorSet();

    /// Builds the interiors described by @a types in @a heap.
    void initialize(const sead::Buffer<InteriorType>& types, sead::Heap* heap);

    /// Returns the interior at @a index, or null when the set is empty.
    Interior* getInterior(s32 index) const;

    /// Returns the number of interiors in the set.
    s32 getNumOfInterior() const;

    /// Sets the room size of every interior in the set.
    void setInteriorSize(f32 size);

private:
    /* 0x08 */ sead::PtrArray<Interior> mInteriors;
    /// When non-negative, getInterior() returns this interior regardless of the requested index.
    /* 0x18 */ s32 mOverrideIndex;
};
KSYS_CHECK_SIZE_NX150(InteriorSet, 0x20);

}  // namespace aal
