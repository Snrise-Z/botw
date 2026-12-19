#include "Game/Actor/Action/actionMsg2CameraReset.h"

#include "Game/Actor/actCameraActorHolder.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

Msg2CameraReset::Msg2CameraReset(const InitArg& arg) : ksys::act::ai::Action(arg) {}

// NON_MATCHING: pure codegen; the MessageType temporary is placed in a different stack slot.
// All instructions and values are identical.
bool Msg2CameraReset::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::acquireCameraActorForMsg2CameraActions(accessor);

    if (accessor.hasProc()) {
        sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08800008),
                         nullptr);
    }

    return true;
}

}  // namespace uking::action
