#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class RuneMgr : public ksys::ActorMessageTransceiver::IHandler {
    // Second, not yet identified polymorphic base (an empty interface).
    u8 _10[0x18 - 0x10];
    RuneMgr();
    SEAD_SINGLETON_DISPOSER(RuneMgr)

public:
    virtual ~RuneMgr();

private:
    int handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

    // TODO: model the rest of the class.
    u8 _38[0x428 - 0x38];
};
KSYS_CHECK_SIZE_NX150(RuneMgr, 0x428);

}  // namespace uking
