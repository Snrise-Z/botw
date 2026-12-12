#include "Game/Actor/Action/actionMessageSenderAlarmLynel.h"

namespace uking::action {

void* MessageSenderAlarmLynel::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
