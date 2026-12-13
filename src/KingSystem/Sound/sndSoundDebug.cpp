#include "KingSystem/Sound/sndSoundDebug.h"

#include <aal/StreamingViewer.h>
#include <cstdarg>

#include "KingSystem/System/PlayReportMgr.h"

namespace ksys::snd {

// NON_MATCHING: the logic is identical; the original spills the loop index to a stack temporary
// and lays out the report block differently, so only instruction scheduling/register allocation
// differ.
void SoundDebug::debugReportStatus() {
    if (!PlayReportMgr::instance()->auto0())
        return;

    for (auto it = PlayingState::begin(); it != PlayingState::end(); ++it) {
        if (mPlayingStateEnabled[*it])
            mPlayingStateFrames[*it] = mPlayingStateFrames[*it] + 1;
        else
            mPlayingStateFrames[*it] = -1;

        if (mPlayingStateFrames[*it] >= 0 && mPlayingStateFrames[*it] % 30 == 0) {
            sead::FixedSafeString<64> message;
            message.appendWithFormat("Snd_%s", (*it).text());
            PlayReportMgr::instance()->reportDebug(message, "KeepState");
        }

        mPlayingStateEnabled[*it] = false;
    }

    if (mStreamingViewer == nullptr)
        return;

    auto result = mStreamingViewer->calc();
    bool changed = false;
    if (mStreamingViewer->mInstanceNum > mMaxInstanceNum) {
        mMaxInstanceNum = mStreamingViewer->mInstanceNum;
        changed = true;
    }
    if (mStreamingViewer->mTrackNum > mMaxTrackNum) {
        mMaxTrackNum = mStreamingViewer->mTrackNum;
        changed = true;
    }
    if (mStreamingViewer->mChannelNum > mMaxChannelNum) {
        mMaxChannelNum = mStreamingViewer->mChannelNum;
        changed = true;
    }

    if (changed) {
        debugReportStatus2(result, 1, "InstanceNum;%d;TrackNum;%d;ChannelNum;%d", mMaxInstanceNum,
                           mMaxTrackNum, mMaxChannelNum);
    }
}

void SoundDebug::debugReportStatus2(bool flag, u64 event, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    sead::FixedSafeString<256> message;
    message.formatV(fmt, args);
    va_end(args);

    sead::FixedSafeString<64> tag;
    tag.appendWithFormat("Snd_%s", ReportEvent(event).text());
    PlayReportMgr::instance()->reportDebug(tag, message);
}

}  // namespace ksys::snd
