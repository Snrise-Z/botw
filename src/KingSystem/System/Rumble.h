#pragma once

#include <heap/seadDisposer.h>
#include <nn/os.h>
#include <prim/seadSafeString.h>
#include <thread/seadMutex.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

class Rumble {
    SEAD_SINGLETON_DISPOSER(Rumble)
    Rumble() = default;
    virtual ~Rumble();

public:
    void init(sead::Heap* heap);
    void calc();

    /// Starts playing the vibration @a pattern for @a length frames.
    void start(u64 pattern, s32 length);

    /// Requests a vibration with a duration in whole seconds rather than a frame count.
    void startForDuration(u64 pattern, u32 seconds);

    void stop();

    /// Empty hook called by RootTask before the singleton is destroyed; it has no effect.
    /// The original is an unnamed nullsub (0x710089b788), so this name is inferred.
    void stopVibration();

    /// Empty hook; its purpose is unknown and the original name is a lambda-like placeholder.
    /// The body (0x7100897fe4) has not been decompiled yet; only its signature is known.
    void __auto0(bool a, bool b);

private:
    // Playback state of the controller vibration pattern currently being used.
    class Pattern {
    public:
        void calc();
        void stop();

    private:
        bool mIsPlaying = false;                            // 0x28
        bool mShouldStart = false;                          // 0x29
        const char* mName = nullptr;                        // 0x30
        u64 mLength = 0;                                    // 0x38 (only the low 32 bits are used)
        nn::os::Tick mStartTick = nn::os::GetSystemTick();  // 0x40
        u32 mDuration = 0;                                  // 0x48
        u32 _4c;                                            // 0x4c
        s32 mIndex = 0;                                     // 0x50
    };

    void printVibrationInfo();

    Pattern mPattern;    // 0x28
    sead::Mutex mMutex;  // 0x58
    u32 _98{};           // 0x98
};
KSYS_CHECK_SIZE_NX150(Rumble, 0xA0);

}  // namespace ksys
