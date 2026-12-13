#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Message sender used by AreaLocation to announce that the player is in a named area.
class AreaLocationInfo : public uking::act::MessageSender {
public:
    ~AreaLocationInfo() override;

    void* getUserData() override;

private:
    // 0x18: the data attached to outgoing messages; its layout has not been decompiled yet.
    alignas(8) u8 mPayload[0x128];
    // 0x140
    ksys::act::BaseProcLink mProcLink;
};
KSYS_CHECK_SIZE_NX150(AreaLocationInfo, 0x150);

}  // namespace uking::action
