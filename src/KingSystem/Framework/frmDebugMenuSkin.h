#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadDebugMenuSkinDefault.h"

namespace ksys::frm {

class DebugMenuSkin : public sead::DebugMenuSkinDefault {
    SEAD_RTTI_OVERRIDE(DebugMenuSkin, sead::DebugMenuSkinDefault)

public:
    DebugMenuSkin();
    ~DebugMenuSkin() override = default;

    /// Scales the font metrics by `scale`.
    void setFontScale(f32 scale);

private:
    f32 mField10;  // 0x10
};
KSYS_CHECK_SIZE_NX150(DebugMenuSkin, 0x18);

}  // namespace ksys::frm
