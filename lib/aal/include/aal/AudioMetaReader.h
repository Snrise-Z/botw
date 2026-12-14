#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "aal/AudioMetaHeader.h"
#include "aal/AudioMetaInfo.h"

namespace aal {

/// Reader for the "AMTA" audio meta format.
class AudioMetaReader {
public:
    AudioMetaReader(const void* data, const char* name);

    f32 getAmplitudePeakValue() const;
    const char* getStringTable() const;
    const void* getData() const { return mData; }

    /// Sample rate of the asset, read from the record's info table entry.
    u32 getSampleRate() const {
        const AudioMetaHeader* header = static_cast<const AudioMetaHeader*>(mData);
        if (header == nullptr)
            return 0;

        const AudioMetaInfo* info = reinterpret_cast<const AudioMetaInfo*>(
            header->mInfoOffset + reinterpret_cast<uintptr_t>(header));
        return info->mSampleRate;
    }

private:
    const void* mData;  // 0x00
};

KSYS_CHECK_SIZE_NX150(AudioMetaReader, 0x8);

}  // namespace aal
