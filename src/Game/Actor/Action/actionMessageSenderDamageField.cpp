#include "Game/Actor/Action/actionMessageSenderDamageField.h"

namespace uking::action {

void* MessageSenderDamageField::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
