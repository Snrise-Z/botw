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
    AwarenessSourcePool();
    ~AwarenessSourcePool();

    s32 getNumSources() const { return mSources.size(); }

    /// Returns whether the underlying source buffer has been allocated.
    bool isBufferReady() const { return mSources.isBufferReady(); }
    void freeBuffer();

    /// Returns the source at the given index, or null if the index is out of range.
    AwarenessSource* getSource(s32 index) const;

    /// Returns the next source that satisfies the filter, or null if there is none.
    AwarenessSource* getNextSource(AwarenessFilter* filter);

    /// Destroys all sources and returns them to the free list.
    void clear() {
        for (s32 i = 0; i < mSources.size(); ++i) {
            AwarenessSource* source = mSources(i);
            source->AwarenessSource::~AwarenessSource();
            *reinterpret_cast<AwarenessSource**>(source) = mFreeList;
            mFreeList = source;
        }
        mSources.clear();
    }

private:
    /* 0x00 */ sead::PtrArray<AwarenessSource> mSources;
    /* 0x10 */ AwarenessSource* mFreeList{};
    /* 0x18 */ u8 _18[0x20 - 0x18]{};
};
KSYS_CHECK_SIZE_NX150(AwarenessSourcePool, 0x20);

}  // namespace ksys::act
