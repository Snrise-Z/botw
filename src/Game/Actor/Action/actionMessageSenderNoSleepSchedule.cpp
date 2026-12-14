#include "Game/Actor/Action/actionMessageSenderNoSleepSchedule.h"

namespace uking::action {

void* MessageSenderNoSleepSchedule::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
