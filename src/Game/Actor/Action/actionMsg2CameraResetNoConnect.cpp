#include "Game/Actor/Action/actionMsg2CameraResetNoConnect.h"

#include "Game/Actor/actCameraActorHolder.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

Msg2CameraResetNoConnect::Msg2CameraResetNoConnect(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

// NON_MATCHING: pure codegen; the MessageType temporary is placed in a different stack slot.
// All instructions and values are identical.
bool Msg2CameraResetNoConnect::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::acquireCameraActorCopy(accessor);

    sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08800009), nullptr);
    return true;
}

}  // namespace uking::action
