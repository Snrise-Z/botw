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
    /// Header of a custom curve blob, followed by one record per segment.
    struct Data {
        u32 mMagic;        // 0x00
        u16 mBom;          // 0x04
        u16 mVersion;      // 0x06
        s32 mNumSegments;  // 0x08

        /// Serialized control point; only the interpolation fields are stored in the blob.
        struct Segment {
            f32 mPos;               // 0x00
            f32 mValue;             // 0x04
            CustomCurveType mType;  // 0x08
            f32 mCoef;              // 0x0c
        };
        Segment mSegments[];  // 0x0c
    };

    const void* mData;  // 0x00
};
KSYS_CHECK_SIZE_NX150(CustomCurveReader, 0x8);

}  // namespace aal
