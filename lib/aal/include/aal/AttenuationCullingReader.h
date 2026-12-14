#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// Reads the parameters of an attenuation culling component from a serialized data blob.
class AttenuationCullingReader {
public:
    AttenuationCullingReader(const void* data);

    /// Returns whether the reader holds a valid data blob.
    bool isValid() const { return mData != nullptr; }

    f32 getCullingDistance() const;
    f32 getCullingMergin() const;
    bool isPriorityDownEnabled() const;

private:
    struct Data {
        u32 magic;               // 0x00
        u16 version;             // 0x04
        u16 revision;            // 0x06
        f32 cullingDistance;     // 0x08
        f32 cullingMargin;       // 0x0c
        u8 priorityDownEnabled;  // 0x10
    };

    const void* mData;   // 0x00
    bool mIsLegacyData;  // 0x08
};
KSYS_CHECK_SIZE_NX150(AttenuationCullingReader, 0x10);

}  // namespace aal
