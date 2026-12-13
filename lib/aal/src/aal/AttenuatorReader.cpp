#include "aal/AttenuatorReader.h"

#include <prim/seadPtrUtil.h>

namespace aal {

/// Whether the reader accepts the serialized attenuator format.
u32 sVersionCompatible = 1;

// NON_MATCHING: only the register assignment for the two version bytes differs (the comparisons
// are otherwise identical); the function size is unchanged.
AttenuatorReader::AttenuatorReader(const void* data) : mData(nullptr) {
    const auto* bytes = static_cast<const u8*>(data);
    const u32 magic = bytes[0] | (static_cast<u32>(bytes[1]) << 8) |
                      (static_cast<u32>(bytes[2]) << 16) | (static_cast<u32>(bytes[3]) << 24);
    if (magic != 0x4e544141)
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

// NON_MATCHING: the original spills the target argument to the stack and reloads it, which also
// changes the load order of the string table fields. The computed string is identical.
sead::SafeString AttenuatorReader::getCurveName(DistanceParamTarget target) const {
    if (!mData)
        return sead::SafeString::cEmptyString;

    const auto* data = static_cast<const Data*>(mData);
    const u32 offset = data->curves[static_cast<s32>(target)].nameOffset;
    const char* name =
        static_cast<const char*>(sead::PtrUtil::addOffset(mData, data->stringTableOffset + offset));
    if (!name)
        return sead::SafeString::cEmptyString;
    return sead::SafeString(name);
}

sead::SafeString AttenuatorReader::getDirectivityName() const {
    if (!mData)
        return sead::SafeString::cEmptyString;

    const auto* data = static_cast<const Data*>(mData);
    const u32 offset = data->directivityNameOffset;
    const char* name =
        static_cast<const char*>(sead::PtrUtil::addOffset(mData, data->stringTableOffset + offset));
    if (!name)
        return sead::SafeString::cEmptyString;
    return sead::SafeString(name);
}

sead::SafeString AttenuatorReader::getCullingName() const {
    if (!mData)
        return sead::SafeString::cEmptyString;

    const auto* data = static_cast<const Data*>(mData);
    const u32 offset = data->cullingNameOffset;
    const char* name =
        static_cast<const char*>(sead::PtrUtil::addOffset(mData, data->stringTableOffset + offset));
    if (!name)
        return sead::SafeString::cEmptyString;
    return sead::SafeString(name);
}

bool AttenuatorReader::isListenerDirectivityEnabled() const {
    if (!mData)
        return false;

    return static_cast<const Data*>(mData)->listenerDirectivityEnabled != 0;
}

bool AttenuatorReader::isOcclusionEnabled() const {
    if (!mData)
        return false;

    return static_cast<const Data*>(mData)->occlusionEnabled != 0;
}

}  // namespace aal
