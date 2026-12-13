#pragma once

#include <basis/seadTypes.h>
#include <controller/seadPatternRumbleAddon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Framework/frmControllerRumbleAddon.h"
#include "KingSystem/Framework/frmRumbleThread.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

// Rumble addon driven by a RumbleThread. Not decompiled yet; only its constructor is called.
class RumbleAddon : public sead::PatternRumbleAddon {
    SEAD_RTTI_OVERRIDE(RumbleAddon, sead::PatternRumbleAddon)

public:
    RumbleAddon(ControllerRumbleAddon* addon, RumbleThread* thread);
    ~RumbleAddon() override;

    void startRumbleImpl_() override;
    void stopRumbleImpl_() override;

private:
    u8 _38[0x40 - 0x38];                  // 0x38
    ControllerRumbleAddon* mRumbleAddon;  // 0x40
    RumbleThread* mThread;                // 0x48
};
KSYS_CHECK_SIZE_NX150(RumbleAddon, 0x50);

}  // namespace ksys::frm
