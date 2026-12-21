#pragma once

#include <common/aglGPUMemBlock.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

/// Uploads decoded movie frames to a GPU buffer and hands them to a render callback.
class VideoRenderer {
public:
    VideoRenderer();
    ~VideoRenderer();

private:
    void* mHandler = nullptr;  // 0x00
    u32 mWidth = 0;            // 0x08
    u32 mHeight = 0;           // 0x0c

    agl::GPUMemBlock<u8> mVertexBuffer;  // 0x10
    agl::GPUMemBlock<u8> mIndexBuffer;   // 0x48

    u8 _80[0x140 - 0x80];  // 0x80

    u32 mFlags = 0;       // 0x140
    u32 mNumPixels = 0;   // 0x144
    u32 mBufferSize = 0;  // 0x148
    u32 _14c;             // 0x14c

    u8* mBuffer = nullptr;      // 0x150
    u32 mCapacity = 0;          // 0x158
    u32 mStart = 0;             // 0x15c
    u32 mCount = 0;             // 0x160
    sead::CriticalSection mCS;  // 0x168
};
KSYS_CHECK_SIZE_NX150(VideoRenderer, 0x1a8);

}  // namespace ksys
