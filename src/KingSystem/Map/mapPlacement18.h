#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}

namespace ksys::map {

class MubinIter;
class PlacementActors;
class Rail;

class Placement18 {
public:
    Rail* parseRail(PlacementActors* pa, u32 idx, const sead::SafeString& unit_config_name,
                    const MubinIter& iter, sead::Heap* heap);
};

}  // namespace ksys::map
