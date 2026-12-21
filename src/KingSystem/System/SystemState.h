#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Resource/resHandle.h"

namespace sead {
class Heap;
}

namespace ksys {
namespace frm {
class Framework;
}
namespace res {
class InitResourceReload;
}

/// Overall initialization state of the KingSystem. checkTeraSystemStatus() treats the states 0
/// and 7 as "still initializing".
struct SystemState {
    u8 _0[0xc];      // 0x00
    u32 frameCount;  // 0x0c
    /// The status of the current game scene; 4 once the scene is fully set up.
    s32 sceneStatus;                              // 0x10
    s32 initState;                                // 0x14
    u8 _18[0x30 - 0x18];                          // 0x18
    frm::Framework* framework;                    // 0x30
    sead::Heap* debugHeap;                        // 0x38
    u8* visualizerShaderData;                     // 0x40
    u8* visualizerShaderDataB;                    // 0x48
    u8 _50[0xb0 - 0x50];                          // 0x50
    res::InitResourceReload* initResourceReload;  // 0xb0
    /// Camera position the game is initialized with.
    sead::Vector3f initialCameraPos;  // 0xb8
    u8 _c4[0x260 - 0xc4];             // 0xc4
    /// Resource unloaded when the NFP-aware King Editor is torn down.
    res::Handle kingEditorRes;  // 0x260
};
extern __attribute__((visibility("hidden"))) SystemState sSystemState;

}  // namespace ksys
