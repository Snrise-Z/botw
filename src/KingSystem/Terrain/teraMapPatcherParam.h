#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Terrain/teraPatchTarget.h"

namespace sead {
class Heap;
}

namespace ksys::tera {

/// Describes the patches a MapPatcher manages.
struct MapPatcherParam {
    sead::Heap* heap;     // 0x00
    PatchTarget target;   // 0x08
    u32 _0c;              // 0x0c
    void* _10;            // 0x10
    u32 widthA;           // 0x18
    u32 heightA;          // 0x1c
    u32 depthA;           // 0x20
    u32 _24;              // 0x24
    void* _28;            // 0x28
    u32 widthB;           // 0x30
    u32 heightB;          // 0x34
    u32 depthB;           // 0x38
    u32 _3c;              // 0x3c
    s32 numPatches;       // 0x40
    s32 maxJobsPerPatch;  // 0x44
};

}  // namespace ksys::tera
