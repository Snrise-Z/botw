#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// Partial definition. Only the size is known so far.
class NavMeshResource {
public:
    NavMeshResource();

private:
    u8 _0[0x48];
};
KSYS_CHECK_SIZE_NX150(NavMeshResource, 0x48);

}  // namespace ksys::phys
