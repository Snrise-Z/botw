#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}  // namespace ksys::act

namespace uking {

class PlayerCarryBoxMgr : public ksys::ActorMessageTransceiver::IHandler {
    // Second, not yet identified polymorphic base (an empty interface).
    u8 _10[0x18 - 0x10];
    PlayerCarryBoxMgr();
    SEAD_SINGLETON_DISPOSER(PlayerCarryBoxMgr)

public:
    virtual ~PlayerCarryBoxMgr();

    void init(sead::Heap* heap);

    void handleCarryBoxEventMaybe(s32 event, ksys::act::BaseProc* actor);

private:
    int handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

    // TODO: model the rest of the class.
    u8 _38[0xc00 - 0x38];
};
KSYS_CHECK_SIZE_NX150(PlayerCarryBoxMgr, 0xc00);

}  // namespace uking
