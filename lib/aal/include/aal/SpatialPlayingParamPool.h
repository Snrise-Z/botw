#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"
#include "aal/SpatialPlayingParam.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Pool of playback parameter objects. The pool preallocates a fixed number of
/// `SpatialPlayingParam` entries and hands them out to playing sounds. Allocation never
/// grows the pool: `alloc()` reuses an inactive entry.
class SpatialPlayingParamPool {
public:
    SpatialPlayingParamPool();
    virtual ~SpatialPlayingParamPool();

    void initialize(s32 num, sead::Heap* heap);
    void finalize();

    SpatialPlayingParam* alloc();
    void free(SpatialPlayingParam* param);

private:
    sead::PtrArray<SpatialPlayingParam> mArray;  // 0x08
    s32 mSearchIndex;                            // 0x18
    sead::CriticalSection mCriticalSection;      // 0x20
};

KSYS_CHECK_SIZE_NX150(SpatialPlayingParamPool, 0x60);

}  // namespace aal
