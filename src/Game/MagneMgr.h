#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class Message;
}

namespace uking {

/// Receiver for the message that carries the magnet follow ratio. The ratio is stored in the
/// payload slot of the base class.
class MessageReceiverMagneFollowRatio : public act::MessageReceiverLink {
public:
    MessageReceiverMagneFollowRatio();
    ~MessageReceiverMagneFollowRatio() override;
    int receive(const ksys::Message& message) override;
};

class MagneMgr {
    SEAD_SINGLETON_DISPOSER(MagneMgr)

public:
    MagneMgr();
    ~MagneMgr();

    class GrabState {
    public:
        GrabState();

    private:
        struct Slot {
            /* 0x00 */ f32 _0;
            /* 0x04 */ f32 _4;
            /* 0x08 */ f32 _8;
            /* 0x0c */ f32 _c = 0.0f;
        };

        struct Entry {
            /* 0x00 */ u64 _0;
            /* 0x08 */ f32 _8;
        };

        /* 0x000 */ Slot mSlots[16];
        /* 0x100 */ MessageReceiverMagneFollowRatio mFollowRatio;
        /* 0x138 */ Entry mEntries[4];
        /* 0x178 */ sead::Vector3f mVec1;
        /* 0x184 */ f32 _184[2];
        /* 0x18c */ sead::Vector3f mVec2;
        /* 0x198 */ u8 _198[0x24];
        /* 0x1bc */ f32 _1bc;
        /* 0x1c0 */ f32 _1c0;
    };
    KSYS_CHECK_SIZE_NX150(GrabState, 0x1c8);

private:
    /* 0x020 */ u8 _20[0x88];
    /* 0x0a8 */ ksys::act::BaseProcLink mGrabbedActorLink;
    /* 0x0b8 */ ksys::act::BaseProcLink mGrabbedActorLink2;
    /* 0x0c8 */ ksys::act::BaseProcLink mMagneForceActorLink;
    /* 0x0d8 */ u8 _d8[0x78];
    /* 0x150 */ GrabState mGrabState;
    /* 0x318 */ u8 _318[0x20];
};
KSYS_CHECK_SIZE_NX150(MagneMgr, 0x338);

}  // namespace uking
