#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// Reads roll-off curve parameters from a serialized data blob.
class RollOffCurveReader {
public:
    RollOffCurveReader(const void* data);

    /// Returns whether the reader holds a valid data blob.
    bool isValid() const { return mData != nullptr; }

    u64 getRollOffModel() const;
    f32 getRefDistance() const;
    f32 getMaxDistance() const;
    f32 getRollOffFactor() const;
    f32 getStartValue() const;
    bool isIncreaseMode() const;
    f32 getCullingStartDistance() const;

private:
    struct Data {
        u32 magic;                 // 0x00
        u16 version;               // 0x04
        u16 revision;              // 0x06
        u32 rollOffModel;          // 0x08
        f32 refDistance;           // 0x0c
        f32 maxDistance;           // 0x10
        f32 rollOffFactor;         // 0x14
        f32 startValue;            // 0x18
        u32 increaseMode;          // 0x1c
        f32 cullingStartDistance;  // 0x20
    };

    const void* mData;   // 0x00
    bool mIsLegacyData;  // 0x08
};
KSYS_CHECK_SIZE_NX150(RollOffCurveReader, 0x10);

}  // namespace aal
