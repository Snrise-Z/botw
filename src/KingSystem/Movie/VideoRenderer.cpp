#include "KingSystem/Movie/VideoRenderer.h"

namespace ksys {

VideoRenderer::VideoRenderer() = default;

// NON_MATCHING: after freeing the frame buffer the compiler emits the zero stores for the ring
// buffer's pointer, capacity and count separately instead of merging them into two wide stores;
// the stores and their values are identical.
VideoRenderer::~VideoRenderer() {
    if (mBuffer) {
        mStart = 0;
        mCount = 0;
        delete[] mBuffer;
        mCount = 0;
        mBuffer = nullptr;
        mCapacity = 0;
    }

    mVertexBuffer.freeBuffer();
    mIndexBuffer.freeBuffer();
}

}  // namespace ksys
