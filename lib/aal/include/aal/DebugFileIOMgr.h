#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace aal {

/// Debug file IO manager. Only the parts used by the curve XML readers are modelled.
class DebugFileIOMgr {
public:
    /// Describes the file that a debug file IO operation works on.
    class DialogArg {
    public:
        DialogArg();

        sead::SafeString mExtension;  // 0x00
        sead::SafeString mFileName;   // 0x10
        sead::SafeString mDirectory;  // 0x20
        sead::SafeString mBaseName;   // 0x30
        sead::SafeString mPath;       // 0x40
        u32 mAlignment;               // 0x50
    };
};

}  // namespace aal
