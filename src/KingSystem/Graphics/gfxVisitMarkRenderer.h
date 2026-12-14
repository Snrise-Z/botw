#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemBlock.h>
#include <common/aglShaderProgram.h>
#include <common/aglShaderProgramArchive.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <heap/seadDisposer.h>
#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Graphics/aglIndexStream.h"
#include "KingSystem/Graphics/aglIndexStreamBlock.h"
#include "KingSystem/Graphics/aglVertexAttribute.h"
#include "KingSystem/Graphics/aglVertexBuffer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::gfx {

/// Renders the marks that are placed on the map after a location has been visited.
class VisitMarkRenderer : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(VisitMarkRenderer)

    VisitMarkRenderer();

public:
    virtual ~VisitMarkRenderer();

private:
    sead::Heap* mHeap;                       // 0x28
    sead::GraphicsContext mGraphicsContext;  // 0x30
    sead::Viewport mViewport;                // 0xa8
    sead::OrthoProjection mProjection;       // 0xd0
    s32 mMaxCount;                           // 0x180
    s32 mElementCount;                       // 0x184
    f32 mLineWidth;                          // 0x188
    u32 _18c;                                // 0x18c (padding for the 64-bit field below)
    /// Zero-initialised, but not read by any decompiled function yet.
    u64 mReserved;  // 0x190
    // Shader parameters uploaded to the "uParamater" uniform; the draw pass stores the element
    // count in the first component.
    s32 mMarkParam[4];                          // 0x198
    agl::ShaderProgram* mShaderProgram;         // 0x1a8
    agl::ShaderProgramArchive* mShaderArchive;  // 0x1b0
    agl::VertexAttribute* mVertexAttribute;     // 0x1b8
    agl::VertexBuffer* mVertexBufferA;          // 0x1c0
    agl::VertexBuffer* mVertexBufferB;          // 0x1c8
    agl::IndexStreamBlock* mIndexBuffer[2];     // 0x1d0
    u32 mIndexCount[2];                         // 0x1e0
    agl::GPUMemBlock<u16> mVertexDataA[2];      // 0x1e8
    u8* mVertexBufferAddrA[2];                  // 0x258
    agl::GPUMemBlock<u8> mVertexDataB[2];       // 0x268
    u8* mVertexBufferAddrB[2];                  // 0x2d8
    bool mFlag;                                 // 0x2e8
};
KSYS_CHECK_SIZE_NX150(VisitMarkRenderer, 0x2f0);

}  // namespace ksys::gfx
