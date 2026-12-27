#pragma once

#include <container/seadOffsetList.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class EnvSeEmitPoint;

/// Tracks the EnvSeEmitPoint actors that are currently emitting a sound, split into one list per
/// emit point kind ("EnvSeEmitPointInsect" and "EnvSeEmitPointBird"). Owned by EnvSePointMgr.
class EnvSeEmitPointList {
public:
    virtual ~EnvSeEmitPointList();

    /// Adds the emit point to the list matching its kind. Returns whether the point was added.
    /// 0x7101029bb0
    bool add(EnvSeEmitPoint* point);
    /// Removes the emit point from whichever list currently holds it.
    /// 0x7101029c98
    void remove(EnvSeEmitPoint* point);

private:
    // Called with mLock held before applying the per-kind culling limit.
    void sortByDistance(sead::OffsetList<EnvSeEmitPoint>* list);

    sead::OffsetList<EnvSeEmitPoint> mLists[2];
    // 0x38: guards both lists.
    sead::CriticalSection mLock;
    // 0x78 .. 0x88
    u8 _78[0x10];
};
KSYS_CHECK_SIZE_NX150(EnvSeEmitPointList, 0x88);

}  // namespace ksys::snd
