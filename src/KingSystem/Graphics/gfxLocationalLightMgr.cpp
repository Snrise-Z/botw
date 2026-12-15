#include "KingSystem/Graphics/gfxLocationalLightMgr.h"

#include <gsys/gsysModelScene.h>
#include "KingSystem/Graphics/gfxCircleLocationalLight.h"
#include "KingSystem/Graphics/gfxCookSetLocationalLight.h"
#include "KingSystem/Graphics/gfxDgnEntranceLocationalLight.h"
#include "KingSystem/Graphics/gfxDgnGoalLocationalLight.h"
#include "KingSystem/Graphics/gfxHeadLocationalLight.h"
#include "KingSystem/Graphics/gfxLineLocationalLight.h"
#include "KingSystem/Graphics/gfxLocationalLightDepthCube.h"
#include "KingSystem/Graphics/gfxLocationalLightRigNode.h"
#include "KingSystem/Graphics/gfxPointLocationalLight.h"
#include "KingSystem/Graphics/gfxRingLocationalLight.h"
#include "KingSystem/Graphics/gfxSearchLocationalLight.h"

namespace ksys::gfx {

// NON_MATCHING: the compiler schedules the vtable address setup and the member initialisers in a
// different order; the same members are initialised with the same values.
LocationalLightMgr::LocationalLightMgr() {}

// NON_MATCHING: the compiler allocates the member addresses and vtable pointers differently and
// schedules the member teardown around the calls; the same members are released in the same order.
LocationalLightMgr::~LocationalLightMgr() {
    mModelScene->getGI().resetCalcLightPrePassCallback();

    mPointLights.destroy();
    mLineLights.destroy();
    mCircleLights.destroy();
    mDgnEntranceLights.destroy();
    mDgnGoalLights.destroy();
    mSearchLights.destroy();
    mCookSetLights.destroy();
    mHeadLights.destroy();
    mRingLights.destroy();
    mRigNodes.destroy();
    mRegistrations.destroy();
    mDepthCubes.destroy();

    if (mShaderPrograms) {
        delete[] mShaderPrograms;
        mShaderPrograms = nullptr;
        mShaderProgramNum = 0;
    }

    for (s32 i = 0; i < static_cast<s32>(mUniformBlockCount); ++i)
        getUniformBlock(i)->destroy();
    if (mUniformBlocks) {
        delete[] mUniformBlocks;
        mUniformBlocks = nullptr;
        mUniformBlockCount = 0;
    }

    mDebugTexturePage0.cleanUp();
    mDebugTexturePage1.cleanUp();
}

}  // namespace ksys::gfx
