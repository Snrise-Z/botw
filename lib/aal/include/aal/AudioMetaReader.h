#pragma once

#include <basis/seadTypes.h>
#include <prim/seadPtrUtil.h>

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

    u32 getSampleRate() const { return mData ? getInfo().mSampleRate : 0; }
    u8 getChannelNum() const { return mData ? getInfo().mChannelNum : 0; }

private:
    const AudioMetaInfo& getInfo() const {
        const auto* header = static_cast<const AudioMetaHeader*>(mData);
        return *static_cast<const AudioMetaInfo*>(
            sead::PtrUtil::addOffset(header, header->mInfoOffset));
    }

    const void* mData;  // 0x00
};

KSYS_CHECK_SIZE_NX150(AudioMetaReader, 0x8);

}  // namespace aal
