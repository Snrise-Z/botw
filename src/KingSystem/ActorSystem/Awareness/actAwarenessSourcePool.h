#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Holds the actors an actor is aware of. The pool owns the AwarenessSource objects and
/// hands them out through a pointer array.
class AwarenessSourcePool {
public:
    s32 getNumSources() const { return mSources.size(); }

    /// Returns the source at the given index, or null if the index is out of range.
    AwarenessSource* getSource(s32 index) const;

    /// Returns the next source that satisfies the filter, or null if there is none.
    AwarenessSource* getNextSource(AwarenessFilter* filter);

private:
    /* 0x00 */ sead::PtrArray<AwarenessSource> mSources;
    /* 0x10 */ u8 _10[0x20 - 0x10];
};
KSYS_CHECK_SIZE_NX150(AwarenessSourcePool, 0x20);

}  // namespace ksys::act
