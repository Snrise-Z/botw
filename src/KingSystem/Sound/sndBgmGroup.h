#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Sound/sndBgmGroupMembers.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

class BgmGroupType;

/// Common group layout and the virtual interface through group playback control.
class BgmGroup {
public:
    virtual ~BgmGroup();
    SEAD_RTTI_BASE(BgmGroup)

    virtual void init(sead::Heap* heap) = 0;
    virtual void calc() = 0;
    virtual void start(f32 fade_sec) = 0;
    virtual void stop(f32 fade_sec) = 0;

    /// Used by the Kokko event to toggle the environment group's SilenceBgm.
    void setBgmEnabled(bool enabled);

protected:
    BgmGroupMembers mMembers;
};
KSYS_CHECK_SIZE_NX150(BgmGroup, 0x90);

}  // namespace ksys::snd
