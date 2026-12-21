#pragma once

#include "KingSystem/Graphics/aglOcclusionQueryCylinder.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

/// Wrapper around an agl cylinder occlusion query that registers every query slot as valid on
/// construction.
class OcclusionQueryCylinder {
public:
    OcclusionQueryCylinder();
    virtual ~OcclusionQueryCylinder();

    void init(sead::Heap* heap);

private:
    agl::cull::OcclusionQueryCylinder mQuery;  // 0x08
    u16 mQueryIndex;                           // 0x98
};
KSYS_CHECK_SIZE_NX150(OcclusionQueryCylinder, 0xa0);

}  // namespace ksys
