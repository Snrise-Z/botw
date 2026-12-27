#pragma once

#include <basis/seadTypes.h>
#include <environment/aglCubeMapMgr.h>
#include <gfx/seadColor.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadAtomic.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysModelRenderUnitNodeArray.h"

namespace sead {
class LookAtCamera;
}  // namespace sead

namespace agl {
class DrawContext;
}

namespace gsys {

class ModelResource;

class ModelCubeMapDrawer : public sead::hostio::Node {
public:
    class CreateArg {
    public:
        CreateArg();
        virtual ~CreateArg();

        ModelResource* mModelResource;  // 0x8
        u32 mMaxModelNum;               // 0x10
        u32 mMaxRenderUnitNum;          // 0x14
    };

    ModelCubeMapDrawer();
    virtual ~ModelCubeMapDrawer();

    /// Sorts the opaque and translucent queues once all units have been collected.
    void update();

    /// Draws the environment cube map of the given view from \a camera, clearing it with \a color.
    void draw(agl::DrawContext* draw_context, s32 view_index, const sead::LookAtCamera* camera,
              const sead::Color4f& color);

private:
    friend class ModelScene;

    u16 mClearFlags;
    /// Steps 0 through 5 draw the faces; step 6 runs the cube map backend.
    u8 mUpdateStep;
    u8 mLodLevel;
    u8 mStepsPerFrame;
    u8 mRequestedStepsPerFrame;
    f32 mNearOverride;
    f32 mFarOverride;
    f32 mNear;
    f32 mFar;
    sead::Atomic<s32> mRenderUnitCount;
    sead::Color4f mClearColor;
    ModelRenderContext mRenderContext;  // 0x038
    ModelRenderUnitNodeArray mRenderUnitNodes;
    ModelRenderQueue mRenderQueues[2];  // Opaque (including alpha test), then translucent.

public:
    /// The manager of the environment cube maps of the scene.
    agl::env::CubeMapMgr mCubeMapMgr;  // 0x458

private:
    u8 _d58[0xec0 - 0xd58];  // 0xd58

public:
    /// The cube map unit the drawer renders, or nullptr when no unit is rendered.
    agl::env::CubeMapMgr::ReservedUnit* mReservedUnit;  // 0xec0

private:
    u8 _ec8[0x1068 - 0xec8];  // 0xec8
};
KSYS_CHECK_SIZE_NX150(ModelCubeMapDrawer, 0x1068);

}  // namespace gsys
