#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {

class TextureHandle;

/// A set of texture handles loaded and released together.
class TextureHandleSet {
public:
    TextureHandleSet();
    virtual ~TextureHandleSet();

    /// Arguments describing a texture set to load. This is the base class for the more
    /// specialised load arguments used by the game (e.g. GameScene's).
    class LoadArg {
        SEAD_RTTI_BASE(LoadArg)
    public:
        LoadArg();
        virtual ~LoadArg();

        u8 mField8 = 0;               // 0x08
        u8 mField9 = 0;               // 0x09
        u8 mFieldA = 1;               // 0x0a
        sead::SafeString mPath;       // 0x10
        sead::Heap* mHeap = nullptr;  // 0x20
        void* mField28 = nullptr;     // 0x28
        void* mField30 = nullptr;     // 0x30
    };
    KSYS_CHECK_SIZE_NX150(LoadArg, 0x38);

private:
    u8 mFlags = 0;                      // 0x08
    u8 _9[0x7];                         // 0x09
    u32 mNumHandles = 0;                // 0x10
    u8 _14[0x4];                        // 0x14
    TextureHandle* mHandles = nullptr;  // 0x18
};
KSYS_CHECK_SIZE_NX150(TextureHandleSet, 0x20);

}  // namespace ksys::res
