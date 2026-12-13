#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace aal {

class AuxBusMgr {
    SEAD_SINGLETON_DISPOSER(AuxBusMgr)

public:
    AuxBusMgr();
    ~AuxBusMgr();

    void setEnvFxSend(f32 send, f32 return_level, f32 fade_rate);
};

}  // namespace aal
