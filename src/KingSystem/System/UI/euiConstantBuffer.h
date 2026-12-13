#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

/// GPU buffer that holds the shader parameters shared by the UI screens. Declared here because
/// the decompiled eui code calls it but its implementation has not been decompiled yet.
class ConstantBuffer {
public:
    /// Configuration used to allocate the buffer.
    struct InitConfig {
        InitConfig();

        u64 _0;  // 0x00
        u64 _8;  // 0x08
        u8 _10;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(InitConfig, 0x18);

    ConstantBuffer();

    void initialize(sead::Heap* heap, const InitConfig& config);
    void map();
    void unmap();

    u8 _0[0x1a8];
    /// Index of the buffer half that is currently active; toggled after every update.
    u8 mBufferIndex;  // 0x1a8
    u8 _1a9[0x1b0 - 0x1a9];
};
KSYS_CHECK_SIZE_NX150(ConstantBuffer, 0x1b0);

}  // namespace eui
