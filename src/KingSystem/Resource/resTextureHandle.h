#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Thread/ManagedTaskHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// A handle to a texture that is loaded by the texture handle manager.
class TextureHandle {
public:
    TextureHandle();
    virtual ~TextureHandle();

private:
    void* _08 = nullptr;                  // 0x08
    void* _10 = nullptr;                  // 0x10
    u8 _18 = 0;                           // 0x18
    u32 _1c = 0;                          // 0x1c
    u32 _20 = 1;                          // 0x20
    void* _28 = nullptr;                  // 0x28
    void* _30 = nullptr;                  // 0x30
    ksys::ManagedTaskHandle mTaskHandle;  // 0x38
};
KSYS_CHECK_SIZE_NX150(TextureHandle, 0x60);

}  // namespace ksys::res
