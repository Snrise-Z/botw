#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::map {

/// Provides information about the map/stage a PlacementMap belongs to.
class MapProperties {
public:
    // getType must precede getMapType so the latter keeps its virtual table slot.
    virtual s32 getType() const = 0;
    virtual bool getMapType(sead::FixedSafeString<32>& map_type) const = 0;
};

}  // namespace ksys::map
