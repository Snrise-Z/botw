#include "Game/Actor/Action/actionMsg2CameraKeepState.h"

#include "Game/Actor/actCameraActorHolder.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

Msg2CameraKeepState::Msg2CameraKeepState(const InitArg& arg) : ksys::act::ai::Action(arg) {}

// NON_MATCHING: pure codegen; the MessageType temporary is placed in a different stack slot.
// All instructions and values are identical.
bool Msg2CameraKeepState::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::acquireCameraActorForMsg2CameraActions(accessor);

    if (accessor.hasProc()) {
        sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x0880000a),
                         nullptr);
    }

    return true;
}

}  // namespace uking::action
