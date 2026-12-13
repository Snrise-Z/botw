#include "Game/Actor/Action/actionMessageSenderRepairParts.h"

namespace uking::action {

void* MessageSenderRepairParts::getUserData() {
    return &mProcLink;
}

}  // namespace uking::action
