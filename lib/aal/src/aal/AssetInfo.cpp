#include "aal/AssetInfo.h"

#include <math/seadMathCalcCommon.h>

#include "aal/AudioMetaEntryTable.h"
#include "aal/AudioMetaHeader.h"
#include "aal/AudioMetaInfo.h"
#include "aal/MarkerInfo.h"
#include "aal/System.h"

namespace aal {

namespace {

// AMTA stores offsets to its records as self-relative offsets.
template <typename T>
const T* getRecord(const void* base, u32 offset) {
    return reinterpret_cast<const T*>(offset + reinterpret_cast<uintptr_t>(base));
}

const AudioMetaInfo* getInfo(const void* data) {
    const auto* header = static_cast<const AudioMetaHeader*>(data);
    return getRecord<AudioMetaInfo>(data, header->mInfoOffset);
}

const AudioMetaEntryTable* getEntryTable(const void* data) {
    const auto* header = static_cast<const AudioMetaHeader*>(data);
    return getRecord<AudioMetaEntryTable>(data, header->mEntryTableOffset);
}

}  // namespace

AssetInfo::AssetInfo()
    : mData(nullptr), mReader(nullptr, nullptr), mCategory(0xff), mIsLoop(false), mIsStream(false),
      mReservedFlags(0), _18(nullptr) {}

void AssetInfo::setup(const void* data, AudioMetaReader* reader) {
    mData = data;
    mReader = *reader;
    if (mReader.mData != nullptr) {
        mCategory = getInfo(mReader.mData)->mCategory;
        if ((getInfo(mReader.mData)->mFlags & 0x4) != 0) {
            mIsLoop = true;
            return;
        }
    } else {
        mCategory = 0xff;
    }
    mIsLoop = false;
}

bool AssetInfo::isValid() const {
    return mReader.mData != nullptr && mCategory != 0xff;
}

bool AssetInfo::getStreamFilePath(sead::BufferedSafeStringBase<char>* out) const {
    if (out == nullptr)
        return false;
    if (mIsStream)
        return true;

    const char* path = System::instance()->getAssetPath();
    const char* name = nullptr;
    if (mReader.mData != nullptr) {
        const u32 string_offset = getInfo(mReader.mData)->mStringOffset;
        const char* string_table = mReader.getStringTable();
        name = string_table == nullptr ? nullptr : string_table + string_offset;
    }

    out->format("%s%s%s", path, name, ".bfstm");
    return true;
}

// NON_MATCHING: the compiler copies the eight bytes of the track with a single 64-bit load/store
// instead of the original pair of 32-bit moves; the copied bytes are identical.
bool AssetInfo::getTrackParam(StreamTrack* track, int index) const {
    if (track == nullptr || static_cast<u32>(index) > 7)
        return false;
    if (mReader.mData == nullptr)
        return false;

    const AudioMetaInfo* info = getInfo(mReader.mData);
    *track = reinterpret_cast<const StreamTrack*>(info->mTrackData)[index];
    return true;
}

bool AssetInfo::getLoopInfo(LoopInfo* info) const {
    if (info == nullptr)
        return false;

    info->isLoop = mReader.mData != nullptr && (getInfo(mReader.mData)->mFlags & 0x4) != 0;
    info->loopStart = mReader.mData != nullptr ? getInfo(mReader.mData)->mLoopStart : 0;
    info->loopEnd = mReader.mData != nullptr ? getInfo(mReader.mData)->mLoopEnd : 0;
    return true;
}

bool AssetInfo::getMarkerInfo(MarkerInfo* info) const {
    if (info == nullptr)
        return false;

    info->mCount = mReader.mData != nullptr ? getEntryTable(mReader.mData)->mCount : 0;
    info->mEntries = mReader.mData != nullptr ?
                         const_cast<AudioMetaEntry*>(getEntryTable(mReader.mData)->mEntries) :
                         nullptr;
    info->mStringTable = mReader.getStringTable();
    return true;
}

// NON_MATCHING: different register allocation and condition-code selection; the computed
// positions are identical.
s32 AssetInfo::addOffsetToPosition(int offset, int start, int end) const {
    s32 pos = start + offset;
    if (mReader.mData == nullptr || (getInfo(mReader.mData)->mFlags & 0x4) == 0)
        return sead::Mathi::max(pos, 0);

    const AudioMetaInfo* info = getInfo(mReader.mData);
    const s32 loop_start = static_cast<s32>(info->mLoopStart);
    const s32 loop_end = static_cast<s32>(info->mLoopEnd);
    if (start >= 1) {
        const s32 wrapped = pos - loop_end;
        if (wrapped < 0)
            return sead::Mathi::max(pos, 0);
        return wrapped + loop_start;
    }

    if (start >= 0)
        return sead::Mathi::max(pos, 0);
    if (end < 1)
        return sead::Mathi::max(pos, 0);
    if (pos >= loop_start)
        return sead::Mathi::max(pos, 0);
    return loop_end + pos - loop_start;
}

}  // namespace aal
