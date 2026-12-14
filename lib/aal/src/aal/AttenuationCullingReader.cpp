#include "aal/AttenuationCullingReader.h"

namespace aal {

extern u32 sVersionCompatible;

// NON_MATCHING: only the register assignment for the two version bytes differs (the comparisons
// are otherwise identical); the function size is unchanged.
AttenuationCullingReader::AttenuationCullingReader(const void* data)
    : mData(nullptr), mIsLegacyData(false) {
    const auto* bytes = static_cast<const u8*>(data);
    const u32 magic = bytes[0] | (static_cast<u32>(bytes[1]) << 8) |
                      (static_cast<u32>(bytes[2]) << 16) | (static_cast<u32>(bytes[3]) << 24);
    if (magic != 0x4c434141)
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

f32 AttenuationCullingReader::getCullingDistance() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->cullingDistance;
}

f32 AttenuationCullingReader::getCullingMergin() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->cullingMargin;
}

bool AttenuationCullingReader::isPriorityDownEnabled() const {
    if (mIsLegacyData)
        return false;

    return static_cast<const Data*>(mData)->priorityDownEnabled != 0;
}

}  // namespace aal
