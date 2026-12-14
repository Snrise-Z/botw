#include "aal/StreamingViewer.h"

#include <nn/atk.h>
#include <nn/atk/SoundArchivePlayer.h>

#include <heap/seadHeap.h>

#include "aal/ATKAccessor.h"

namespace aal {

StreamingViewer::StreamingViewer()
    : mIsPlayReportEnabled(false), mEnabled(false), mInstanceNum(0), mStreamSoundCount(0),
      mTrackNum(0), mStreamTrackCount(0), mChannelNum(0), mStreamChannelCount(0),
      mTrackList(nullptr), mReadCount(0), mReadCountPeak(0), mReadCountTotal(0) {}

StreamingViewer::~StreamingViewer() {}

// NON_MATCHING: register allocation and instruction selection differ (object and track pointers
// are held in different registers and the pool capacity is computed with an equivalent but
// differently selected sequence); the emitted function is four bytes shorter.
void StreamingViewer::initialize(sead::Heap* heap) {
    nn::atk::SoundArchivePlayer* player = ATKAccessor::getSoundArchivePlayer();
    if (player == nullptr)
        return;

    nn::atk::SoundArchive::SoundArchivePlayerInfo info;
    if (!player->GetSoundArchive()->ReadSoundArchivePlayerInfo(&info))
        return;

    mStreamSoundCount = info.mStreamSoundCount;
    mStreamTrackCount = info.mStreamSoundTrackCount;
    mStreamChannelCount = info.mStreamChannelCount;

    mTrackList = new (heap, 8) sead::ObjList<Track>;
    mTrackList->allocBuffer(mStreamSoundCount + 2, heap);

    auto end = mTrackList->end();
    for (auto it = mTrackList->begin(); it != end; ++it)
        it->reset();
}

// NON_MATCHING: register allocation and instruction scheduling only; the emitted function has the
// same size as the original.
void StreamingViewer::calc() {
    if (!mIsPlayReportEnabled && !mEnabled)
        return;

    if (ATKAccessor::getSoundArchivePlayer() == nullptr)
        return;

    auto end = mTrackList->end();
    for (auto it = mTrackList->begin(); it != end;) {
        Track& track = *it;
        ++it;
        if (track.mIsActive) {
            track.mIsActive = false;
        } else {
            track.reset();
            mTrackList->erase(&track);
        }
    }

    if (mReadCount > 0)
        mReadCount = 0;
}

void StreamingViewer::BeginRead(void* handle) {
    if (mReadCount > 0x1e)
        return;

    s32 index = mReadCount.increment();
    mReadEntries[index].mHandle = handle;
    mReadEntries[index].mIsEnd = 0;
}

void StreamingViewer::EndRead(void* handle) {
    if (mReadCount > 0x1e)
        return;

    s32 index = mReadCount.increment();
    mReadEntries[index].mHandle = handle;
    mReadEntries[index].mIsEnd = 1;
}

}  // namespace aal
