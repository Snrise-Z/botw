/**
 * @file image.h
 * @brief JPEG decoding library.
 */

#pragma once

#include <basis/seadTypes.h>

// The pinned nnsdk and nnheaders revisions both declare only the first 0x38 bytes of
// nn::image::JpegDecoder. The decoder really is 0x50 bytes (EXIF state follows the fields below),
// so the full type is declared here to reserve the right amount of stack space.

namespace nn::image {

enum JpegStatus {
    OK = 0,
    INVALID_FORMAT = -32,
    UNSUPPORTED_FORMAT = -33,
    OUT_OF_MEMORY = -64,
};

enum PixelFormat { RGBA32, RGB24 };

enum ProcessStage { UNREGISTERED = 0, REGISTERED = 1, ANALYZED = 2 };

/// The analyzed dimensions of an image, in pixels.
struct Dimension {
    s32 width;
    s32 height;
};

class JpegDecoder {
public:
    JpegDecoder();
    virtual ~JpegDecoder();

    void SetImageData(void const* source, u64 size);
    void SetResolutionDenominator(s32 denominator);
    nn::image::JpegStatus Analyze();
    nn::image::Dimension GetAnalyzedDimension() const;
    s64 GetAnalyzedWorkBufferSize() const;
    JpegStatus Decode(void* out, u64 size, s32 alignment, void* work, u64 work_size);

    ProcessStage mProcessStage;  // 0x08
    void* mData;                 // 0x10
    s64 mSize;                   // 0x18
    s32 _20;                     // 0x20
    PixelFormat mFormat;         // 0x24
    Dimension mImgDimensions;    // 0x28
    s64 _30;                     // 0x30
    // Fields related to EXIF processing; the decoder is 0x50 bytes.
    u8 mExif[0x50 - 0x38];  // 0x38
};

}  // namespace nn::image
