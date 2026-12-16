#pragma once

// Minimal declarations for the NEX online library (NintendoSDK-NEX). Only the
// pieces used by the game are declared here; the real headers are not part of
// this repository.

#include <nn/nex/BackEndServices.h>
#include <nn/nex/CallContext.h>
#include <nn/nex/DataStoreClient.h>
#include <nn/nex/DataStoreClientTemplate.h>
#include <nn/nex/DataStorePreparePostParam.h>
#include <nn/nex/GlobalVariables.h>
#include <nn/nex/InstanceControl.h>
#include <nn/nex/InstanceHolder.h>
#include <nn/nex/InstanceTable.h>
#include <nn/nex/InstantiationContext.h>
#include <nn/nex/MemAllocator.h>
#include <nn/nex/MemoryManager.h>
#include <nn/nex/NgsFacade.h>
#include <nn/nex/ProtocolCallContext.h>
#include <nn/nex/RefCountedObject.h>
#include <nn/nex/RootObject.h>
#include <nn/nex/Scheduler.h>
#include <nn/nex/String.h>
#include <nn/nex/SystemError.h>
#include <nn/nex/ThreadVariable.h>
#include <nn/nex/ThreadVariableRoot.h>
#include <nn/nex/UtilityClient.h>
#include <nn/nex/_DDL_DataStorePersistenceInitParam.h>
#include <nn/nex/_DDL_DataStorePreparePostParam.h>
#include <nn/nex/qBuffer.h>
#include <nn/nex/qMap.h>
#include <nn/nex/qResult.h>

namespace nn::nex {

// Game name used when logging in to the NEX servers.
extern const char* g_LoginServiceName;

}  // namespace nn::nex
