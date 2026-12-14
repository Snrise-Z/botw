#include "Game/Actor/Action/actionAreaLocationInfo.h"

namespace uking::action {

void* AreaLocationInfo::getUserData() {
    return &mPayload;
}

}  // namespace uking::action
