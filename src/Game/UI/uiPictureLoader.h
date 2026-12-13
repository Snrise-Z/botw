#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Thread/TaskData.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Asynchronous picture loader (used by the album, the pause menu, etc.).
/// Only the load argument struct has been decompiled so far.
class PictureLoader {
public:
    struct LoadArg : public ksys::TaskData {
        SEAD_RTTI_OVERRIDE(LoadArg, ksys::TaskData)

        LoadArg();
        virtual ~LoadArg();

        sead::FixedSafeString<64> mPath;  // 0x08
        sead::FixedSafeString<64> mName;  // 0x60
        sead::SafeString mSuffix;         // 0xb8
        s32 _c8 = 8;                      // 0xc8
        u16 _cc = 0;                      // 0xcc
        s32 _d0 = 100;                    // 0xd0
    };
    KSYS_CHECK_SIZE_NX150(LoadArg, 0xd8);
};

}  // namespace uking::ui
