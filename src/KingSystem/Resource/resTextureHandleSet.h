#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// A set of texture handles loaded and released together.
class TextureHandleSet {
public:
    TextureHandleSet();
    virtual ~TextureHandleSet();

    class LoadArg;

private:
    u8 _8 = 0;            // 0x08
    u8 _9[0x7];           // 0x09
    u32 _10 = 0;          // 0x10
    u8 _14[0x4];          // 0x14
    void* _18 = nullptr;  // 0x18
};
KSYS_CHECK_SIZE_NX150(TextureHandleSet, 0x20);

}  // namespace ksys::res
