#include "Game/Actor/Action/actionAreaLocationInfo.h"

namespace uking::action {

AreaLocationInfo::~AreaLocationInfo() = default;

void* AreaLocationInfo::getUserData() {
    return mPayload;
}

}  // namespace uking::action
