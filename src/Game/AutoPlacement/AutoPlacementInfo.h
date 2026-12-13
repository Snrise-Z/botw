#pragma once

#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

/// A named area used to decide whether a position may be used for auto placement.
class AutoPlacementInfo {
public:
    /// One entry of a map static mubin that describes a rectangular area.
    struct Area {
        sead::Vector3f mPos;  // 0x00
        u32 _0c;              // 0x0c
        u32 _10;              // 0x10
        u16 mUnk14;           // 0x14
        u16 mFlags;           // 0x16
    };

    AutoPlacementInfo(const char* name, s32 num_areas, const char* const* area_names);
    virtual ~AutoPlacementInfo();

    bool init();

private:
    // The class has not been decompiled yet; only the size is known.
    u8 _0[0x590 - 8];
};
KSYS_CHECK_SIZE_NX150(AutoPlacementInfo, 0x590);

/// The names of the areas that forbid auto placement, in the order used by AutoPlacementInfo.
extern const char* const* sNonAutoPlacementAreaNames;

}  // namespace uking
