#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace aal {

enum class DistanceParamTarget : s32;

/// Reads attenuator parameters from a serialized data blob.
class AttenuatorReader {
public:
    AttenuatorReader(const void* data);

    /// Returns whether the reader holds a valid data blob.
    bool isValid() const { return mData != nullptr; }

    sead::SafeString getCurveName(DistanceParamTarget target) const;
    sead::SafeString getDirectivityName() const;
    sead::SafeString getCullingName() const;
    bool isListenerDirectivityEnabled() const;
    bool isOcclusionEnabled() const;

private:
    struct Data {
        u32 magic;              // 0x00
        u16 version;            // 0x04
        u16 revision;           // 0x06
        u32 stringTableOffset;  // 0x08
        struct Curve {
            u32 nameOffset;  // 0x00
            u32 _4;          // 0x04
        };
        Curve curves[5];                 // 0x0c
        u32 directivityNameOffset;       // 0x34
        u32 cullingNameOffset;           // 0x38
        u32 listenerDirectivityEnabled;  // 0x3c
        u32 occlusionEnabled;            // 0x40
    };

    const void* mData;  // 0x00
};
static_assert(sizeof(AttenuatorReader) == 0x8, "aal::AttenuatorReader size mismatch");

}  // namespace aal
