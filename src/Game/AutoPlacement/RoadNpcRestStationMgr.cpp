#include "Game/AutoPlacement/RoadNpcRestStationMgr.h"

#include <container/seadSafeArray.h>

namespace uking {
// Force the emission of SafeArray<RoadNpcRestStationMgr::Npc, 45>::~SafeArray(), whose only
// instantiation lives in RoadNpcRestStationMgr's destructor, which has not been decompiled yet.
void forceSafeArrayInstantiation() {
    [[maybe_unused]] sead::SafeArray<RoadNpcRestStationMgr::Npc, 45> npcs;
}
}  // namespace uking
