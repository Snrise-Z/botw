#pragma once

#include <basis/seadTypes.h>
#include <framework/seadTaskParameter.h>
#include "KingSystem/Utils/Types.h"

namespace uking::frm {

/// The settings for sead::HostIOMgr that RootTask configures.
/// sead's HostIOMgr::Parameter is not modelled in this tree, so its TaskParameter base and the
/// fields written here are declared explicitly; the layout matches the original binary.
struct HostIOMgrParameter : sead::TaskParameter {
    u32 heapSize;   // 0x238
    u32 heapSize2;  // 0x23c
    u32 heapSize3;  // 0x240
    u32 _244;       // 0x244
    u32 _248;       // 0x248
    u32 flags;      // 0x24c
    bool _250;      // 0x250
};
KSYS_CHECK_SIZE_NX150(HostIOMgrParameter, 0x28);

}  // namespace uking::frm
