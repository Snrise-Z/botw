#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

/// Font manager for scalable (system) fonts. Declared here because the decompiled eui code calls
/// it but its implementation has not been decompiled yet.
class ScalableFontMgr {
public:
    void update();
};

/// Manages the fonts used by the UI. Declared here because the decompiled eui code calls it but
/// its implementation has not been decompiled yet.
class FontMgr {
    SEAD_SINGLETON_DISPOSER(FontMgr)
public:
    virtual ~FontMgr();

    u8 _28[0x58 - 0x28];
    ScalableFontMgr* mScalableFontMgr;  // 0x58
};
KSYS_CHECK_SIZE_NX150(FontMgr, 0x60);

}  // namespace eui
