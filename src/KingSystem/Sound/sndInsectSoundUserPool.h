#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Sound/sndSLinkSoundEmitter.h"

namespace ksys::snd {

/// Borrowed from EnvSePointMgr. The trailing pool fields are not modeled; only the slots
/// and their playback controls are defined here. Do not construct or delete the pool.
class InsectSoundUserPool {
    InsectSoundUserPool();
    virtual ~InsectSoundUserPool();
    InsectSoundUserPool(const InsectSoundUserPool&) = delete;
    InsectSoundUserPool& operator=(const InsectSoundUserPool&) = delete;

public:
    void init(sead::Heap* heap);
    void finalize();
    void calc();

    s32 play(const sead::SafeString& user_name, const sead::Vector3f& position, s32 point_index);
    void stop(s32 playback_id, s32 fade_time);
    bool isPlaying(s32 playback_id);

private:
    struct Slot : SLinkSoundEmitter {
        ~Slot() override;

        using SLinkSoundEmitter::isFading;
        const char* getLoadedUserName() const;
        void onPreEmit(xlink2::UserInstanceSLink* user) override;
        void onPostEmit(xlink2::UserInstanceSLink* user, xlink2::HandleSLink* handle) override;

        sead::Vector3f mPosition{0.0f, 0.0f, 0.0f};
        s32 mPlaybackId = 0;
        s32 mPointIndex = -1;
    };
    KSYS_CHECK_SIZE_NX150(Slot, 0xb8);

    Slot* findSlot(const sead::SafeString& user_name);

    static constexpr s32 NumSlots = 6;
    Slot mSlots[NumSlots];
    SoundXLinkUserPool* mUserPool;
    sead::CriticalSection mLock;
    u32 mNextPlaybackId;
};

}  // namespace ksys::snd
