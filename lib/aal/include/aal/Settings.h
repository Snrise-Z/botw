#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// Global audio settings owned by aal::System. Only the field used by decompiled code is named;
/// the rest of the layout is not modelled yet.
class Settings : public sead::hostio::Node {
public:
    Settings();

    /// Length of one audio frame in seconds, used to advance time based values by one frame.
    f32 getFrameDelta() const { return mFrameDelta; }

private:
    u8 _08[0x1c];     // 0x08
    f32 mFrameDelta;  // 0x24
    u8 _28[0x38];     // 0x28
};

KSYS_CHECK_SIZE_NX150(Settings, 0x60);

}  // namespace aal
