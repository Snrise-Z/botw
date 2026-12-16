#pragma once

#include <basis/seadTypes.h>
#include <mc/seadJob.h>
#include <prim/seadSafeString.h>

#include <environment/aglEnvObjBuffer.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneBuffer.h"
#include "gsys/gsysModelSceneFx.h"
#include "gsys/gsysModelSceneGI.h"
#include "gsys/gsysModelScenePfx.h"
#include "gsys/gsysModelSceneShadow.h"

namespace sead {
class Heap;
}

namespace gsys {

class EffectModelDrawMgr;
class GPUStressAnalyzer;
class ModelSceneConfig;
class ModelSceneDebug;
class SnapshotTextureMgr;

/// A scene that manages the models of the game world.
class ModelScene {
public:
    /// The data needed to create a ModelScene.
    struct CreateArg {
        CreateArg();

        u32 mNumViews;                                     // 0x00
        sead::SafeString mName;                            // 0x08
        u64 mFlags;                                        // 0x18
        agl::env::EnvObjBuffer::AllocateArg mAllocateArg;  // 0x20
    };

    /// A job that runs one of the scene's update or rendering steps.
    class Job : public sead::Job {
    public:
        ~Job() override;
        void invoke() override;

    private:
        ModelScene* mScene;  // 0x18
        /// The step this job runs; steps that are not used are set to an out-of-range value.
        s32 mType;  // 0x20
        s32 mArg1;  // 0x24
        s32 mArg2;  // 0x28
    };
    KSYS_CHECK_SIZE_NX150(Job, 0x30);

    EffectModelDrawMgr* getEffectModelDrawMgr() const { return mEffectModelDrawMgr; }

    /// Number of views this scene is drawn for.
    u32 getNumViews() const { return mNumViews; }

    /// True once the scene has finished initializing.
    bool isPrepared() const { return (mFlags & 1) != 0; }
    f32 getFadeValue() const { return mFadeValue; }

    ModelSceneFx& getFx() { return mFx; }
    const ModelSceneFx& getFx() const { return mFx; }
    ModelSceneBuffer& getBuffer() { return mBuffer; }
    const ModelSceneBuffer& getBuffer() const { return mBuffer; }

    ModelSceneGI& getGI() { return mGI; }
    const ModelSceneGI& getGI() const { return mGI; }
    ModelSceneShadow& getShadow() { return mShadow; }
    const ModelSceneShadow& getShadow() const { return mShadow; }

private:
    void invokeCalcWorld_(s32 index);
    void invokeCalcRenderView_(s32 index, s32 view);
    void invokeCalcDrawBackGroundView_(s32 index, s32 view);

    u8 _0[0x108];                             // 0x000
    u32 mNumViews;                            // 0x108
    u8 _10c[4];                               // 0x10c
    void* mViews;                             // 0x110
    ModelSceneConfig* mConfig;                // 0x118
    u8 _120[0x19c8 - 0x120];                  // 0x120
    ModelSceneShadow mShadow;                 // 0x19c8
    ModelScenePfx mPfx;                       // 0x3190
    ModelSceneFx mFx;                         // 0x3478
    EffectModelDrawMgr* mEffectModelDrawMgr;  // 0x3758
    u8 _3760[0x3778 - 0x3760];                // 0x3760
    ModelSceneBuffer mBuffer;                 // 0x3778
    ModelSceneGI mGI;                         // 0x4ea0
    u8 _5550[0x56c0 - 0x5550];                // 0x5550
    ModelSceneDebug* mDebug;                  // 0x56c0
    u8 _56c8[0x5d81 - 0x56c8];                // 0x56c8
    /// Scene state flags: bit 0 set once prepared, bit 5 set while a layer is bound.
    u8 mFlags;                  // 0x5d81
    u8 _5d82[0x5d84 - 0x5d82];  // 0x5d82
    /// Rendering flags; bit 3 is set while the render buffers are recalculated.
    u32 mRenderFlags;                         // 0x5d84
    u8 _5d88[0x5da4 - 0x5d88];                // 0x5d88
    f32 mFadeValue;                           // 0x5da4
    SnapshotTextureMgr* mSnapshotTextureMgr;  // 0x5da8
    u8 _5db0[0x5e78 - 0x5db0];                // 0x5db0
    GPUStressAnalyzer* mGPUStressAnalyzer;    // 0x5e78
};

}  // namespace gsys
