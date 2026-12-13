#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// A listener that is attached to a texture handle.
class TextureHandleListener {
public:
    TextureHandleListener();
    virtual ~TextureHandleListener();

private:
    u64 _08 = ~u64(0);  // 0x08
    u32 _10 = ~u32(0);  // 0x10
};
KSYS_CHECK_SIZE_NX150(TextureHandleListener, 0x18);

}  // namespace ksys::res
