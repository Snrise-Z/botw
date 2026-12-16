#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemBlock.h>
#include <common/aglTextureData.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/aglIndexStream.h"
#include "KingSystem/Graphics/aglLightPrePass.h"
#include "KingSystem/Graphics/aglVertexAttribute.h"
#include "KingSystem/Graphics/aglVertexBuffer.h"
#include "KingSystem/Graphics/gfxCircleLocationalLight.h"
#include "KingSystem/Graphics/gfxCookSetLocationalLight.h"
#include "KingSystem/Graphics/gfxDgnEntranceLocationalLight.h"
#include "KingSystem/Graphics/gfxDgnGoalLocationalLight.h"
#include "KingSystem/Graphics/gfxHeadLocationalLight.h"
#include "KingSystem/Graphics/gfxLightList.h"
#include "KingSystem/Graphics/gfxLineLocationalLight.h"
#include "KingSystem/Graphics/gfxLocationalLightDepthCube.h"
#include "KingSystem/Graphics/gfxLocationalLightRigNode.h"
#include "KingSystem/Graphics/gfxPointLocationalLight.h"
#include "KingSystem/Graphics/gfxPrePassLightMgr.h"
#include "KingSystem/Graphics/gfxRingLocationalLight.h"
#include "KingSystem/Graphics/gfxSearchLocationalLight.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class ShaderProgram;
}

namespace gsys {
class ModelScene;
}

namespace ksys::gfx {

class LocationalLight;

/// Manager for the lights that are placed in the world.
class LocationalLightMgr : public sead::hostio::Node {
public:
    LocationalLightMgr();
    virtual ~LocationalLightMgr();

    // RTTI helpers used by PrePassLightMgr's RTTI chain. LocationalLightMgr itself is not a
    // polymorphic RTTI class in the original binary, so it only provides the static helpers.
    static const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfoStatic() {
        static const sead::RuntimeTypeInfo::Derive<
            agl::lght::LightPrePass::LightPrePassLightMgrBase>
            typeInfo;
        return &typeInfo;
    }

    static bool
    checkDerivedRuntimeTypeInfoStatic(const sead::RuntimeTypeInfo::Interface* typeInfo) {
        const sead::RuntimeTypeInfo::Interface* clsTypeInfo = getRuntimeTypeInfoStatic();
        if (typeInfo == clsTypeInfo)
            return true;

        return agl::lght::LightPrePass::LightPrePassLightMgrBase::checkDerivedRuntimeTypeInfoStatic(
            typeInfo);
    }

    /// Unregisters a light of any locational light type.
    void removeLight(LocationalLight* light);

    /// Returns the list the locational lights register their depth cubes with.
    LightList<LocationalLightDepthCube>& getList() { return mDepthCubes; }

    /// A light that is queued for registration with the manager.
    struct Registration {
        sead::CriticalSection mCS;  // 0x00
        u8 _40[0x20];               // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Registration, 0x60);

    agl::UniformBlock* getUniformBlock(s32 index) {
        return u32(index) < mUniformBlockCount ? &mUniformBlocks[index] : mUniformBlocks;
    }

private:
    sead::CriticalSection mCS;                                 // 0x08
    u32 mShaderProgramNum = 0;                                 // 0x48
    agl::ShaderProgram** mShaderPrograms = nullptr;            // 0x50
    gsys::ModelScene* mModelScene = nullptr;                   // 0x58
    u64 _60 = 0x1ffc1ff00000;                                  // 0x60
    LightList<PointLocationalLight> mPointLights;              // 0x68
    LightList<LineLocationalLight> mLineLights;                // 0xd8
    LightList<CircleLocationalLight> mCircleLights;            // 0x148
    LightList<DgnEntranceLocationalLight> mDgnEntranceLights;  // 0x1b8
    LightList<DgnGoalLocationalLight> mDgnGoalLights;          // 0x228
    LightList<SearchLocationalLight> mSearchLights;            // 0x298
    LightList<CookSetLocationalLight> mCookSetLights;          // 0x308
    LightList<HeadLocationalLight> mHeadLights;                // 0x378
    LightList<RingLocationalLight> mRingLights;                // 0x3e8
    LightList<LocationalLightRigNode> mRigNodes;               // 0x458
    LightList<Registration> mRegistrations;                    // 0x4c8
    LightList<LocationalLightDepthCube> mDepthCubes;           // 0x538
    u32 _5a8 = 0;                                              // 0x5a8
    u32 _5ac;                                     // 0x5ac (not initialised by the ctor)
    u32 mUniformBlockCount = 0;                   // 0x5b0
    agl::UniformBlock* mUniformBlocks = nullptr;  // 0x5b8
    agl::TextureData mTextureData;                // 0x5c0
    agl::TextureSampler mTextureSampler;          // 0x6e8
    void* _858 = nullptr;                         // 0x858
    u32 _860 = 0;                                 // 0x860
    void* _868 = nullptr;                         // 0x868
    u8 _870[0x20];                                // 0x870
    PrePassLightMgr mPrePassLightMgr;             // 0x890
    LocationalLightMgr* _8c8 = this;              // 0x8c8
    u32 _8d0 = 0;                                 // 0x8d0
    u32 _8d4 = 0;                                 // 0x8d4

    agl::VertexAttribute mVertexAttribute0;  // 0x8d8
    agl::VertexAttribute mVertexAttribute1;  // 0xab8

    agl::GPUMemBlock<LocationalLightMgr> mGPUMemBlock0;  // 0xc98
    agl::GPUMemBlock<u16> mIndexMemBlock0;               // 0xcd0
    agl::VertexBuffer mVertexBuffer0;                    // 0xd08
    agl::IndexStream mIndexStream0;                      // 0xe28
    agl::VertexAttribute mVertexAttribute2;              // 0xe88

    agl::GPUMemBlock<LocationalLightMgr> mGPUMemBlock1;  // 0x1068
    agl::GPUMemBlock<u16> mIndexMemBlock1;               // 0x10a0
    agl::VertexBuffer mVertexBuffer1;                    // 0x10d8
    agl::IndexStream mIndexStream1;                      // 0x11f8
    agl::VertexAttribute mVertexAttribute3;              // 0x1258

    s32 _1438 = -1;         // 0x1438
    void* _1440 = nullptr;  // 0x1440
    u8 _1448[0x10];         // 0x1448

    agl::utl::DebugTexturePage mDebugTexturePage0;  // 0x1458
    agl::utl::DebugTexturePage mDebugTexturePage1;  // 0x1698
};
KSYS_CHECK_SIZE_NX150(LocationalLightMgr, 0x18d8);

inline const sead::RuntimeTypeInfo::Interface* PrePassLightMgr::getRuntimeTypeInfoStatic() {
    static const sead::RuntimeTypeInfo::Derive<LocationalLightMgr> typeInfo;
    return &typeInfo;
}

inline bool PrePassLightMgr::checkDerivedRuntimeTypeInfoStatic(
    const sead::RuntimeTypeInfo::Interface* typeInfo) {
    const sead::RuntimeTypeInfo::Interface* clsTypeInfo = getRuntimeTypeInfoStatic();
    if (typeInfo == clsTypeInfo)
        return true;

    return LocationalLightMgr::checkDerivedRuntimeTypeInfoStatic(typeInfo);
}

}  // namespace ksys::gfx
