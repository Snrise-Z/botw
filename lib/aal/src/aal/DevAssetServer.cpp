#include "aal/DevAssetServer.h"

namespace aal {

void DevAssetServer::calc() {}

bool DevAssetServer::sendCommand(comm::Command, int) {
    return false;
}

bool DevAssetServer::sendPreviewLocateCommand(u32, u32, u32) {
    return false;
}

}  // namespace aal
