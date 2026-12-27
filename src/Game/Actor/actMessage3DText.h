#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// A 3D message balloon and its text. It resolves a message label in one of the event/shout
/// message sets and drives the balloon's countdown through a timer.
class Message3DText {
public:
    Message3DText();
    ~Message3DText();

    /// Builds the message set for @a actor. @a shout selects the "ShoutMsg/Shout_" set used for
    /// shouts; otherwise the "EventFlowMsg/" set is used. For the hidden Korok actors the
    /// message set uses their shared group name.
    void init(ksys::act::Actor* actor, bool shout);

    /// Looks @a label up in the message set and, if it exists, queues the balloon for @a actor
    /// with the given display @a duration.
    void set(const sead::SafeString& label, f32 duration);

private:
    /* 0x00 */ ksys::act::Actor* mActor{};
    /* 0x08 */ sead::FixedSafeString<80> mMessageSet;
    /* 0x70 */ sead::FixedSafeString<64> mLabel;
    /// Set to have an existing balloon closed before the new message is shown.
    /* 0xc8 */ bool mRecreateBalloon{true};
    /// Set while the balloon shows the current message; cleared when a new message is queued.
    /* 0xc9 */ bool mBalloonUpToDate{true};
    /* 0xcc */ ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(Message3DText, 0xd8);

}  // namespace uking::act
