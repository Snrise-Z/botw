#include "aal/RollOffCurveReader.h"

namespace aal {

extern u32 sVersionCompatible;

// NON_MATCHING: only the register assignment for the two version bytes differs (the comparisons
// are otherwise identical); the function size is unchanged.
RollOffCurveReader::RollOffCurveReader(const void* data) : mData(nullptr), mIsLegacyData(false) {
    const auto* bytes = static_cast<const u8*>(data);
    const u32 magic = bytes[0] | (static_cast<u32>(bytes[1]) << 8) |
                      (static_cast<u32>(bytes[2]) << 16) | (static_cast<u32>(bytes[3]) << 24);
    if (magic != 0x434f5241)
        return;

    const auto* d = static_cast<const Data*>(data);
    const u16 version = d->version;
    const u8 high = version >> 8;
    const u8 low = version & 0xff;
    const bool compatible = (low == 0xff && high == 0xfe) || !(low == 0xfe && high == 0xff);
    if (compatible != sVersionCompatible)
        return;

    if (d->revision == 2) {
        mData = data;
    } else if (d->revision == 1) {
        mIsLegacyData = true;
        mData = data;
    }
}

u64 RollOffCurveReader::getRollOffModel() const {
    if (!mData)
        return 0;
    return static_cast<const Data*>(mData)->rollOffModel;
}

f32 RollOffCurveReader::getRefDistance() const {
    if (!mData)
        return 1.0f;
    return static_cast<const Data*>(mData)->refDistance;
}

f32 RollOffCurveReader::getMaxDistance() const {
    if (!mData)
        return 0.0f;
    return static_cast<const Data*>(mData)->maxDistance;
}

f32 RollOffCurveReader::getRollOffFactor() const {
    if (!mData)
        return 1.0f;
    return static_cast<const Data*>(mData)->rollOffFactor;
}

f32 RollOffCurveReader::getStartValue() const {
    if (!mData)
        return 1.0f;
    return static_cast<const Data*>(mData)->startValue;
}

bool RollOffCurveReader::isIncreaseMode() const {
    if (!mData)
        return false;
    return static_cast<const Data*>(mData)->increaseMode != 0;
}

f32 RollOffCurveReader::getCullingStartDistance() const {
    if (!mData)
        return 1.0f;
    if (mIsLegacyData)
        return 0.0f;
    return static_cast<const Data*>(mData)->cullingStartDistance;
}

}  // namespace aal
