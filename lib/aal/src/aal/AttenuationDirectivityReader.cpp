#include "aal/AttenuationDirectivityReader.h"

namespace aal {

extern u32 sVersionCompatible;

// NON_MATCHING: only the register assignment for the two version bytes differs (the comparisons
// are otherwise identical); the function size is unchanged.
AttenuationDirectivityReader::AttenuationDirectivityReader(const void* data) : mData(nullptr) {
    const auto* bytes = static_cast<const u8*>(data);
    const u32 magic = bytes[0] | (static_cast<u32>(bytes[1]) << 8) |
                      (static_cast<u32>(bytes[2]) << 16) | (static_cast<u32>(bytes[3]) << 24);
    if (magic != 0x41415244)
        return;

    const auto* d = static_cast<const Data*>(data);
    const u16 version = d->version;
    const u8 high = version >> 8;
    const u8 low = version & 0xff;
    const bool compatible = (low == 0xff && high == 0xfe) || !(low == 0xfe && high == 0xff);
    if (compatible != sVersionCompatible || d->revision != 1)
        return;

    mData = data;
}

f32 AttenuationDirectivityReader::getInnerConeAngle() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->innerConeAngle;
}

f32 AttenuationDirectivityReader::getOuterConeAngle() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->outerConeAngle;
}

f32 AttenuationDirectivityReader::getOuterReduction() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->outerReduction;
}

f32 AttenuationDirectivityReader::getOuterFilter() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->outerFilter;
}

}  // namespace aal
