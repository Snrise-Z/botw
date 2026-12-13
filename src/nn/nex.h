#pragma once

// Minimal declarations for the NEX online library (NintendoSDK-NEX). Only the
// pieces used by the game are declared here; the real headers are not part of
// this repository.

#include <nn/nex/CallContext.h>
#include <nn/nex/DataStoreClient.h>
#include <nn/nex/GlobalVariables.h>
#include <nn/nex/MemoryManager.h>
#include <nn/nex/NexAllocator.h>
#include <nn/nex/NgsFacade.h>
#include <nn/nex/ProtocolCallContext.h>
#include <nn/nex/RootObject.h>
#include <nn/nex/UtilityClient.h>
#include <nn/nex/qMap.h>
#include <nn/nex/qResult.h>

namespace nn::nex {

// Game name used when logging in to the NEX servers.
extern const char* g_LoginServiceName;

}  // namespace nn::nex
