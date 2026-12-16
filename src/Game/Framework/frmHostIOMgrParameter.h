#pragma once

#include <basis/seadTypes.h>
#include <framework/seadTaskParameter.h>
#include "KingSystem/Utils/Types.h"

namespace uking::frm {

/// The settings for sead::HostIOMgr that RootTask configures.
/// LIBRARY GAP (sead): sead::HostIOMgr::Parameter is modelled as an empty placeholder in sead and
/// submodules cannot be modified, so its TaskParameter base and the fields written by RootTask are
/// declared here instead. The layout matches the original binary (offsets below are relative to the
/// start of this struct); use sead::HostIOMgr::Parameter directly once sead models its fields.
struct HostIOMgrParameter : sead::TaskParameter {
    u32 heapSize;   // 0x08
    u32 heapSize2;  // 0x0c
    u32 heapSize3;  // 0x10
    u32 _14;        // 0x14
    u32 _18;        // 0x18
    u32 flags;      // 0x1c
    bool _20;       // 0x20
};
KSYS_CHECK_SIZE_NX150(HostIOMgrParameter, 0x28);

}  // namespace uking::frm
