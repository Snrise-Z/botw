#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Geometry and parameters of a nav mesh user edge. Only the fields decompiled code writes are
/// known so far; the rest keep their offset-based names.
struct NavMeshUserEdgeConfig {
    NavMeshUserEdgeConfig() {}

    /// The four vertices of the quad that describes the edge. They are filled in by
    /// UserEdgeActor::onEnterCalcInit.
    sead::Vector3f mVertex[4];  // 0x00
    /// Parameters copied from the placement/link data; their meaning is not known yet.
    f32 _30 = 1.0f;           // 0x30
    u64 _38 = 0;              // 0x38
    u64 _40 = 0;              // 0x40
    u32 _48 = 2;              // 0x48
    void* mHolder = nullptr;  // 0x50
    u16 _58 = 1;              // 0x58
};
KSYS_CHECK_SIZE_NX150(NavMeshUserEdgeConfig, 0x60);

}  // namespace uking::act
