#include "aal/UnitDistanceCurveReader.h"

namespace aal {

// The serialized units distance curve format shares the version check with the attenuator reader.
extern u32 sVersionCompatible;

// NON_MATCHING: only the register assignment for the two version bytes differs (the comparisons
// are otherwise identical); the function size is unchanged.
UnitDistanceCurveReader::UnitDistanceCurveReader(const void* data) : mData(nullptr) {
    const auto* bytes = static_cast<const u8*>(data);
    const u32 magic = bytes[0] | (static_cast<u32>(bytes[1]) << 8) |
                      (static_cast<u32>(bytes[2]) << 16) | (static_cast<u32>(bytes[3]) << 24);
    if (magic != 0x43445541)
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

UnitDistanceCurve::CurveType UnitDistanceCurveReader::getCurveType() const {
    if (!mData)
        return UnitDistanceCurve::CurveType();

    return static_cast<const Data*>(mData)->curveType;
}

f32 UnitDistanceCurveReader::getStartValue() const {
    if (!mData)
        return 1.0f;

    return static_cast<const Data*>(mData)->startValue;
}

f32 UnitDistanceCurveReader::getEndValue() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->endValue;
}

f32 UnitDistanceCurveReader::getHoldDistance() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->holdDistance;
}

f32 UnitDistanceCurveReader::getUnitDistance() const {
    if (!mData)
        return 1.0f;

    return static_cast<const Data*>(mData)->unitDistance;
}

f32 UnitDistanceCurveReader::getDecayRatio() const {
    if (!mData)
        return 0.5f;

    return static_cast<const Data*>(mData)->decayRatio;
}

f32 UnitDistanceCurveReader::getCullingStartDistance() const {
    if (!mData)
        return 0.0f;

    return static_cast<const Data*>(mData)->cullingStartDistance;
}

}  // namespace aal
