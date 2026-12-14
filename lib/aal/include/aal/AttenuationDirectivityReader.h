#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// Reads the parameters of an attenuation directivity component from a serialized data blob.
class AttenuationDirectivityReader {
public:
    AttenuationDirectivityReader(const void* data);

    /// Returns whether the reader holds a valid data blob.
    bool isValid() const { return mData != nullptr; }

    f32 getInnerConeAngle() const;
    f32 getOuterConeAngle() const;
    f32 getOuterReduction() const;
    f32 getOuterFilter() const;

private:
    struct Data {
        u32 magic;           // 0x00
        u16 version;         // 0x04
        u16 revision;        // 0x06
        f32 innerConeAngle;  // 0x08
        f32 outerConeAngle;  // 0x0c
        f32 outerReduction;  // 0x10
        f32 outerFilter;     // 0x14
    };

    const void* mData;  // 0x00
};
KSYS_CHECK_SIZE_NX150(AttenuationDirectivityReader, 0x08);

}  // namespace aal
