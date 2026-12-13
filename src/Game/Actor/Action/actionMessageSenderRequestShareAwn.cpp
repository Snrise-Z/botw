#include "Game/Actor/Action/actionMessageSenderRequestShareAwn.h"

namespace uking::action {

void* MessageSenderRequestShareAwn::getUserData() {
    return &mProcLink;
}

}  // namespace uking::action
