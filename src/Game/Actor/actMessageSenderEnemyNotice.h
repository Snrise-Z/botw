#pragma once

#include <math/seadVector.h>
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Sends a message that tells nearby actors about something the sender noticed.
/// The message payload is shared with the receiving actor through getUserData().
class MessageSenderEnemyNotice : public MessageSender {
public:
    explicit MessageSenderEnemyNotice(ksys::act::Actor& actor)
        : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

    ~MessageSenderEnemyNotice() override;

    void* getUserData() override { return &mTargetLink; }

    /// The actor the notice is about.
    /* 0x18 */ ksys::act::BaseProcLink mTargetLink;
    /// The actor that sent the notice.
    /* 0x28 */ ksys::act::BaseProcLink mSenderLink;
    /* 0x38 */ s32 mNoticeType = 0x7fffffff;
    /* 0x3c */ s32 mPriority = 0;
    /* 0x40 */ sead::Vector3f mPos = sead::Vector3f::zero;
    /// Whether the notice is forced; 0 means a normal notice, 2 forces it.
    /* 0x4c */ u8 mIsForce = 0;
    /// Guards the payload while an actor is filling it in.
    /* 0x50 */ SpinLock mLock;

private:
    static constexpr u32 cMessageType = 0x08000006;
};
KSYS_CHECK_SIZE_NX150(MessageSenderEnemyNotice, 0x58);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed the sender, like in the original. The translation unit that owns the vtable
// expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef MESSAGE_SENDER_ENEMY_NOTICE_EMIT_OUT_OF_LINE_DTOR
inline MessageSenderEnemyNotice::~MessageSenderEnemyNotice() = default;
#endif

}  // namespace uking::act
