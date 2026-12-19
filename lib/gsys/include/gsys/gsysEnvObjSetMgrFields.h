#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <environment/aglEnvObjSet.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Layout mirror of the environment object set array that agl::env::EnvObjSetMgr keeps private.
struct EnvObjSetMgrFields {
    u8 _00[0x1f0];                                    // 0x000
    sead::PtrArray<agl::env::EnvObjSet> mEnvObjSets;  // 0x1f0
};
KSYS_CHECK_SIZE_NX150(EnvObjSetMgrFields, 0x200);

}  // namespace gsys
