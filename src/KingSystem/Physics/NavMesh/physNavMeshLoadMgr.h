#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// Partial definition. Only the members needed to construct the object are modelled.
class NavMeshLoadMgr {
public:
    NavMeshLoadMgr();
    virtual ~NavMeshLoadMgr();

private:
    u8 _8[0x198 - 0x8];
};
KSYS_CHECK_SIZE_NX150(NavMeshLoadMgr, 0x198);

}  // namespace ksys::phys
