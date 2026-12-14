#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "aal/AudioMetaHeader.h"

namespace aal {

/// Reader for the "AMTA" audio meta format.
class AudioMetaReader {
public:
    AudioMetaReader(const void* data, const char* name);

    f32 getAmplitudePeakValue() const;
    const char* getStringTable() const;
    const void* getData() const { return mData; }

private:
    const void* mData;  // 0x00
};

KSYS_CHECK_SIZE_NX150(AudioMetaReader, 0x8);

}  // namespace aal
