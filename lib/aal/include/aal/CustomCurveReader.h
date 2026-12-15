#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "aal/CustomCurveSegment.h"

namespace aal {

/// Reads a custom curve from a serialized data blob.
class CustomCurveReader {
public:
    CustomCurveReader(const void* data);

    /// Returns whether the reader holds a valid data blob.
    bool isValid() const { return mData != nullptr; }

    s32 getNumOfSegments() const;

    /// Returns the @a index -th segment of the blob (only the interpolation fields are valid).
    const CustomCurveSegment* getSegmentParam(s32 index) const;

private:
    const void* mData;  // 0x00
};
KSYS_CHECK_SIZE_NX150(CustomCurveReader, 0x8);

}  // namespace aal
