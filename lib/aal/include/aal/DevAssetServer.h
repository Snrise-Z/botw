#pragma once

#include <basis/seadTypes.h>

#include "aal/comm/Command.h"

namespace aal {

/// Sends developer asset commands to the audio server. Stubbed in the release build.
class DevAssetServer {
public:
    void calc();

    bool sendCommand(comm::Command command, int param);
    bool sendPreviewLocateCommand(u32 id, u32 position, u32 loopEnd);
};

}  // namespace aal
