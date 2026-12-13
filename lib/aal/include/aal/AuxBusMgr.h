#pragma once

#include <basis/seadTypes.h>

namespace aal {

class AuxBusMgr {
public:
    static AuxBusMgr* instance() { return sInstance; }

    void setEnvFxSend(f32 send, f32 return_level, f32 fade_rate);

private:
    static AuxBusMgr* sInstance;
};

}  // namespace aal
