#pragma once

#include <Havok/Common/Base/Math/hkMath.h>
#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A single Havok AI nav-mesh edge record produced when a nav mesh user edge is registered. The
/// Havok AI library is not decompiled yet, so the record is only modelled as the raw Havok vector
/// data it holds.
struct NavMeshUserEdgeEntry {
    hkVector4f mData[5];
};
KSYS_CHECK_SIZE_NX150(NavMeshUserEdgeEntry, 0x50);

}  // namespace uking::act
