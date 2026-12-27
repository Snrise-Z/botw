#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"
#include "xlink2/xlink2Event.h"
#include "xlink2/xlink2HandleSLink.h"

namespace ksys::snd {

class SoundXLinkUserEntry;
class SoundXLinkUserPool;

/// Plays an asset through a pooled SLink user. A user change waits until the current event ends.
class SLinkSoundEmitter {
public:
    SLinkSoundEmitter();
    virtual ~SLinkSoundEmitter();

    void init(SoundXLinkUserPool* pool, const sead::SafeString& asset_key);
    virtual void finalize();
    virtual void calc();

    bool isReady() const;
    void play(const sead::SafeString& user_name);
    void replay();
    void stop(s32 fade_time);

    /// Includes pending requests as well as events that have already started.
    bool isPlaying();
    bool isFree() const;
    const char* getUserName() const;
    xlink2::UserInstanceSLink* getUserInstance() const;

protected:
    bool isFading() {
        auto* event = mHandle.getEvent();
        return event && event->getCreateId() == u32(mHandle.getCreateId()) &&
               event->getBitFlag().isOnBit(4);
    }

    /// The same pair of hooks brackets searchAndEmit for immediate and deferred playback.
    virtual void onPreEmit(xlink2::UserInstanceSLink* user) {}
    virtual void onPostEmit(xlink2::UserInstanceSLink* user, xlink2::HandleSLink* handle) {}

private:
    void releaseUser();
    bool hasActiveEvent();
    void fadeAndCancel(bool loops_only, s32 fade_time);
    void emit();

    bool mInitialized;
    sead::FixedSafeString<64> mPendingUserName;
    bool mEmitPending;
    sead::SafeString mAssetKey;
    xlink2::HandleSLink mHandle;
    SoundXLinkUserPool* mPool;
    SoundXLinkUserEntry* mEntry;
};
KSYS_CHECK_SIZE_NX150(SLinkSoundEmitter, 0xa0);

}  // namespace ksys::snd
