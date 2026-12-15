#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <container/seadPtrArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Graphics/gfxCircleLocationalLight.h"
#include "KingSystem/Graphics/gfxCookSetLocationalLight.h"
#include "KingSystem/Graphics/gfxDgnEntranceLocationalLight.h"
#include "KingSystem/Graphics/gfxDgnGoalLocationalLight.h"
#include "KingSystem/Graphics/gfxHeadLocationalLight.h"
#include "KingSystem/Graphics/gfxLightList.h"
#include "KingSystem/Graphics/gfxLineLocationalLight.h"
#include "KingSystem/Graphics/gfxLocationalLightDepthCube.h"
#include "KingSystem/Graphics/gfxLocationalLightMgrBase.h"
#include "KingSystem/Graphics/gfxLocationalLightRigNode.h"
#include "KingSystem/Graphics/gfxPointLocationalLight.h"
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

/// The data shared by the locational light manager and the RTTI root: the per-type light pools
/// and the texture resources that are shared by all locational lights.
///
/// This is kept separate because the original class is laid out with the PrePassLightMgr data
/// after this data; putting the members directly in LocationalLightMgr would shift every offset.
class LocationalLightMgrCore : public LocationalLightMgrBase {
    SEAD_RTTI_OVERRIDE(LocationalLightMgrCore, LocationalLightMgrBase)
public:
    __attribute__((always_inline)) LocationalLightMgrCore() = default;
    __attribute__((always_inline)) ~LocationalLightMgrCore() = default;

    /// A light that is queued for registration with the manager.
    struct Registration {
        sead::CriticalSection mCS;  // 0x00
        u8 _40[0x20];               // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Registration, 0x60);

    agl::UniformBlock* getUniformBlock(s32 index) {
        return u32(index) < mUniformBlockCount ? &mUniformBlocks[index] : mUniformBlocks;
    }

protected:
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
};
KSYS_CHECK_SIZE_NX150(LocationalLightMgrCore, 0x890);

}  // namespace ksys::gfx
