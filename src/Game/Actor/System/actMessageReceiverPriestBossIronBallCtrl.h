#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossIronBallCtrl : public MessageReceiverLink {
public:
    ~MessageReceiverPriestBossIronBallCtrl() override;
    int receive(const ksys::Message& message) override;

private:
    struct Payload {
        /* 0x00 */ u32 _0;
        /* 0x04 */ u32 _4;
        /* 0x08 */ u32 _8;
        /* 0x0c */ u32 _c;
        /* 0x10 */ SpinLock lock;
        /* 0x14 */ u32 _14;
        /* 0x18 */ ksys::act::BaseProcLink link;
    };

    /* 0x34 */ u32 _34;
    /* 0x38 */ u32 _38;
    /* 0x3c */ u32 _3c;
    /* 0x40 */ u32 _40;
    /* 0x44 */ u32 _44;
    /* 0x48 */ SpinLock mLock;
    /* 0x4c */ u32 _4c;
    /* 0x50 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossIronBallCtrl, 0x60);

}  // namespace uking::act
