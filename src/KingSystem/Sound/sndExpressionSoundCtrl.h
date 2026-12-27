#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace xlink2 {
class HandleSLink;
class UserInstanceSLink;
}  // namespace xlink2

namespace ksys::snd {

/// Controls sound expressions such as slow motion and dialogue ducking.
/// Only the members and methods used by decompiled code are modelled.
class ExpressionSoundCtrl {
    SEAD_SINGLETON_DISPOSER(ExpressionSoundCtrl)

    ExpressionSoundCtrl();
    virtual ~ExpressionSoundCtrl();

public:
    /// Starts the slow expression effect described by `type`.
    void startSlow(s64 type);
    /// Ends the slow expression effect.
    void endSlow(s64 type);
    /// Ends the slow expression effect if it is still playing.
    void endSlowIfActive();

    xlink2::HandleSLink playSound(const sead::SafeString& name);

    void notifyBeginTalk();
    void notifyEndTalk();
    void setSkipTalkNotification(bool skip);

    xlink2::UserInstanceSLink* getUserInstanceSLink() const { return mUserInstanceSLink; }
    s32 getState() const { return mState; }

private:
    xlink2::UserInstanceSLink* mUserInstanceSLink = nullptr;
    s32 mState = 2;  // 0x30
};

}  // namespace ksys::snd
