#include "aal/MarkerInfo.h"

#include "aal/AudioMetaEntry.h"

namespace aal {

const char* MarkerInfo::getName(int index) const {
    if (mCount == 0)
        return nullptr;

    const AudioMetaEntry& entry = mEntries[index];
    return mStringTable + entry.mNameOffset;
}

u32 MarkerInfo::getStartPos(int index) const {
    if (mCount == 0)
        return 0;

    return mEntries[index].mStartPos;
}

AudioMetaEntry* MarkerInfo::getMetaData(int index) const {
    if (mCount == 0)
        return nullptr;

    return &mEntries[index];
}

}  // namespace aal
