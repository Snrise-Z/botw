#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Thread/MessageBroker.h"

namespace uking {

// TODO: incomplete. Only the singleton machinery has been decompiled so far.
class DebugBoardMgr : public ksys::IMessageBroker {
    SEAD_SINGLETON_DISPOSER(DebugBoardMgr)

public:
    virtual ~DebugBoardMgr();

    bool hasLoadingScreenStarted();
};

}  // namespace uking
