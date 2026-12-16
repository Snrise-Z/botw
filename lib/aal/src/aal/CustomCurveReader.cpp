#include "aal/CustomCurveReader.h"

#include <prim/seadEndian.h>

namespace aal {

namespace {

// The tag is read from raw bytes so that it does not depend on the file's byte order.
constexpr u32 cMagic = 'A' | ('C' << 8) | ('T' << 16) | ('C' << 24);

inline u32 readTag(const u8* data) {
    return data[0] | (data[1] << 8) | (data[2] << 16) | (data[3] << 24);
}

}  // namespace

CustomCurveReader::CustomCurveReader(const void* data) : mData(nullptr) {
    const Data* header = static_cast<const Data*>(data);

    if (readTag(static_cast<const u8*>(data)) != cMagic)
        return;

    if (sead::Endian::markToEndian(header->mBom) != sead::Endian::getHostEndian())
        return;

    if (header->mVersion != 1)
        return;

    mData = data;
}

s32 CustomCurveReader::getNumOfSegments() const {
    if (mData == nullptr)
        return 0;

    return static_cast<const Data*>(mData)->mNumSegments;
}

const CustomCurveSegment* CustomCurveReader::getSegmentParam(s32 index) const {
    if (mData == nullptr)
        return nullptr;

    if (index >= static_cast<const Data*>(mData)->mNumSegments)
        return nullptr;

    const Data* header = static_cast<const Data*>(mData);
    const Data::Segment* segment = &header->mSegments[index];
    return reinterpret_cast<const CustomCurveSegment*>(segment);
}

}  // namespace aal
