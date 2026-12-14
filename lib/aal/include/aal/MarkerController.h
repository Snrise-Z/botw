#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/AssetInfo.h"

namespace aal {

class MarkerInfo;
class SoundSource;

/// Tracks the playback position of a sound source and reports when it crosses a marker of the
/// source's asset. The caller installs a callback that receives the crossing events.
class MarkerController {
public:
    /// A marker crossing reported to the marker callback.
    struct MarkerCallbackInfo {
        SoundSource* mSoundSource;  // 0x00
        s32 mState;                 // 0x08
        u32 mMetaData;              // 0x0c
        const char* mName;          // 0x10
        s32 mPosition;              // 0x18
        u32 mLength;                // 0x1c
        s32 mRangeEnd;              // 0x20
        bool mIsInitial;            // 0x24
    };

    KSYS_CHECK_SIZE_NX150(MarkerCallbackInfo, 0x28);

    using MarkerCallback = void (*)(const MarkerCallbackInfo& info, void* userData);

    MarkerController();

    void setup(SoundSource* source);
    void reset();

    void calcMarker(int samplePos, int loopCount);

    void setMarkerCallback(MarkerCallback callback, int offset, void* userData);
    s32 getMarkerSamplePos(const sead::SafeString& name) const;

private:
    void checkMarkerInfo_(const MarkerInfo& info, int rangeStart, int rangeEnd,
                          const AssetInfo::LoopInfo& loopInfo, bool isInitial);

    SoundSource* mSoundSource;  // 0x00
    MarkerInfo* mMarkerInfo;    // 0x08
    MarkerCallback mCallback;   // 0x10
    s32 mMarkerOffset;          // 0x18
    void* mCallbackArg;         // 0x20
    s32 mLastSamplePos;         // 0x28
    s32 mStartSamplePos;        // 0x2c
};

KSYS_CHECK_SIZE_NX150(MarkerController, 0x30);

}  // namespace aal
