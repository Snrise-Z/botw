#pragma once

#include <common/aglGPUMemBlock.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglIndexStream.h"
#include "KingSystem/Graphics/aglVertexAttribute.h"
#include "KingSystem/Graphics/aglVertexBuffer.h"
#include "KingSystem/Graphics/gfxLocationalLightMgrCore.h"
#include "KingSystem/Graphics/gfxPrePassLightMgr.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class LocationalLight;

/// Manager for the lights that are placed in the world.
class LocationalLightMgr : public LocationalLightMgrCore {
    SEAD_RTTI_OVERRIDE(LocationalLightMgr, LocationalLightMgrCore)
public:
    LocationalLightMgr();
    virtual ~LocationalLightMgr();

    /// Unregisters a light of any locational light type.
    void removeLight(LocationalLight* light);

    /// Returns the list the locational lights register their depth cubes with.
    LightList<LocationalLightDepthCube>& getList() { return mDepthCubes; }

private:
    PrePassLightMgr mPrePassLightMgr;  // 0x890
    LocationalLightMgr* _8c8 = this;   // 0x8c8
    void* _8d0 = nullptr;              // 0x8d0

    agl::VertexAttribute mVertexAttribute0;  // 0x8d8
    agl::VertexAttribute mVertexAttribute1;  // 0xab8

    agl::GPUMemBlock<LocationalLightMgr> mGPUMemBlock0;  // 0xc98
    agl::GPUMemBlock<u16> mIndexMemBlock0;               // 0xcd0
    agl::VertexBuffer mVertexBuffer0;                    // 0xd08
    agl::IndexStream mIndexStream0;                      // 0xe28
    agl::VertexAttribute mVertexAttribute2;              // 0xe88

    agl::GPUMemBlockT<LocationalLightMgr> mGPUMemBlock1;  // 0x1068
    agl::GPUMemBlockT<u16> mIndexMemBlock1;               // 0x10a0
    agl::VertexBuffer mVertexBuffer1;                     // 0x10d8
    agl::IndexStream mIndexStream1;                       // 0x11f8
    agl::VertexAttribute mVertexAttribute3;               // 0x1258

    s32 _1438 = -1;         // 0x1438
    void* _1440 = nullptr;  // 0x1440
    u8 _1448[0x10];         // 0x1448

    agl::utl::DebugTexturePage mDebugTexturePage0;  // 0x1458
    agl::utl::DebugTexturePage mDebugTexturePage1;  // 0x1698
};
KSYS_CHECK_SIZE_NX150(LocationalLightMgr, 0x18d8);

}  // namespace ksys::gfx
