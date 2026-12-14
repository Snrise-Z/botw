#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// Per-frame statistics collected by a model scene.
class ModelSceneStatistics {
public:
    void clear();

private:
    u8 _00[0xc];  // 0x00
    // Volatile so the compiler keeps the individual clearing stores the original performs.
    volatile u32 mCounter0;   // 0x0c
    volatile u32 mCounter1;   // 0x10
    volatile u32 mCounter2;   // 0x14
    volatile u32 mCounter3;   // 0x18
    volatile u32 mCounter4;   // 0x1c
    volatile u32 mCounter5;   // 0x20
    volatile u32 mCounter6;   // 0x24
    volatile u32 mCounter7;   // 0x28
    volatile u32 mCounter8;   // 0x2c
    volatile u32 mCounter9;   // 0x30
    volatile u32 mCounter10;  // 0x34
    volatile u32 mCounter11;  // 0x38
    volatile u32 mCounter12;  // 0x3c
    volatile u32 mCounter13;  // 0x40
    volatile u32 mCounter14;  // 0x44
    volatile u32 mCounter15;  // 0x48
    volatile u32 mCounter16;  // 0x4c
};

}  // namespace gsys
