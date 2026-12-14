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
    /// Key of the texture handle the listener is attached to; ~0 while unset.
    u32 mKey = ~u32(0);  // 0x08
    u32 _0c = ~u32(0);   // 0x0c
    /// Counter used to deduplicate change notifications for the same generation.
    u32 mGeneration = ~u32(0);  // 0x10
};
KSYS_CHECK_SIZE_NX150(TextureHandleListener, 0x18);

}  // namespace ksys::res
