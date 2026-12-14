#include "KingSystem/Graphics/gfxVisitMarkRenderer.h"

namespace ksys::gfx {

VisitMarkRenderer::VisitMarkRenderer()
    : mHeap(nullptr), mMaxCount(0), mElementCount(0), mLineWidth(5.0f), mReserved(0),
      mShaderProgram(nullptr), mShaderArchive(nullptr), mVertexAttribute(nullptr),
      mVertexBufferA(nullptr), mVertexBufferB(nullptr), mFlag(false) {
    mIndexBuffer[0] = nullptr;
    mIndexBuffer[1] = nullptr;
    mIndexCount[0] = 0;
    mIndexCount[1] = 0;
}

VisitMarkRenderer::~VisitMarkRenderer() {
    if (mShaderArchive) {
        delete mShaderArchive;
        mShaderArchive = nullptr;
    }

    if (mVertexAttribute) {
        delete mVertexAttribute;
        mVertexAttribute = nullptr;
    }

    if (mVertexBufferA) {
        delete mVertexBufferA;
        mVertexBufferA = nullptr;
    }

    if (mVertexBufferB) {
        delete mVertexBufferB;
        mVertexBufferB = nullptr;
    }

    for (int i = 0; i < 2; ++i) {
        if (mIndexBuffer[i]->mStream) {
            delete mIndexBuffer[i]->mStream;
            mIndexBuffer[i]->mStream = nullptr;
        }
        mIndexBuffer[i]->mBlock.freeBuffer();
        mVertexDataA[i].freeBuffer();
        mVertexDataB[i].freeBuffer();
    }

    mHeap->destroy();
}

SEAD_SINGLETON_DISPOSER_IMPL(VisitMarkRenderer)

}  // namespace ksys::gfx
