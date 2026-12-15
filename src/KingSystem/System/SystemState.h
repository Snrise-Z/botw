#pragma once

#include <basis/seadTypes.h>

namespace ksys {
namespace res {
class InitResourceReload;
}

/// Overall initialization state of the KingSystem. checkTeraSystemStatus() treats the states 0
/// and 7 as "still initializing".
struct SystemState {
    u8 _0[0x14];                                  // 0x00
    s32 initState;                                // 0x14
    u8 _18[0xb0 - 0x18];                          // 0x18
    res::InitResourceReload* initResourceReload;  // 0xb0
};
extern __attribute__((visibility("hidden"))) SystemState sSystemState;

}  // namespace ksys
