#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <cull/aglOcclusionQueryDrawer.h>
#include <environment/aglEnvObjMgr.h>
#include <environment/aglEnvObjSetMgr.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <lght/aglPlanarReflection.h>
#include <mc/seadJob.h>
#include <mc/seadJobQueue.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysEffectModelDrawMgr.h"
#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysIModelProcedural.h"
#include "gsys/gsysIModelScenePassCallback.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelJobQueue.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelSceneAreaEnv.h"
#include "gsys/gsysModelSceneBuffer.h"
#include "gsys/gsysModelSceneComponent.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysModelSceneDebug.h"
#include "gsys/gsysModelSceneEnv.h"
#include "gsys/gsysModelSceneFx.h"
#include "gsys/gsysModelSceneGI.h"
#include "gsys/gsysModelScenePfx.h"
#include "gsys/gsysModelSceneShadow.h"
#include "gsys/gsysModelSceneStatistics.h"
#include "gsys/gsysParticleScene.h"
#include "gsys/gsysSnapshotTextureMgr.h"

namespace sead {
class Heap;
class WorkerMgr;
}  // namespace sead

namespace agl {
class DrawContext;
class RenderBuffer;
class TextureData;
}  // namespace agl

namespace gsys {

class Layer3D;
class ParticleMgr;

/// A scene that manages the models of the game world.
class ModelScene : public IModelProcedural, public sead::IDisposer, public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(ModelScene, IModelProcedural)
public:
    /// The data needed to create a ModelScene.
    struct CreateArg {
        CreateArg();

        u32 mNumViews;                                     // 0x00
        sead::SafeString mName;                            // 0x08
        IModelScenePassCallback* mPassCallback;            // 0x18
        agl::env::EnvObjBuffer::AllocateArg mAllocateArg;  // 0x20
    };

    /// A job that runs one of the scene's update or rendering steps.
    class Job : public sead::Job {
    public:
        ~Job() override;
        void invoke() override;

    private:
        friend class ModelScene;

        ModelScene* mScene;  // 0x18
        /// The step this job runs; steps that are not used are set to an out-of-range value.
        s32 mType;  // 0x20
        s32 mArg1;  // 0x24
        s32 mArg2;  // 0x28
    };
    KSYS_CHECK_SIZE_NX150(Job, 0x30);

    struct FrameTimer {
        f32 mMax;    // 0x00
        f32 mValue;  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(FrameTimer, 0x08);

    static ModelScene* create(const sead::SafeString& name, const CreateArg& arg, sead::Heap* heap);

    virtual ~ModelScene();

    /// Draws the procedural render unit with the given material index.
    void drawProcedural(s32 index, ModelRenderCache* cache) const;

    /// The first view also supplies the environment data for the cube map.
    void setEnvStruct(int view, int index, void* data, unsigned long size);

    /// Adds the particle group \a group to the view \a view, or to every view when it is negative.
    void addParticleGroup(s32 group, s32 view);
    /// Removes every particle group of the view \a view, or of every view when it is negative.
    void clearParticleGroup(s32 view);

    bool isSnapshotMgrEnabled() const;
    void skipDraw();

    /// The manager of the effect models of the scene; its storage belongs to ModelSceneFx.
    EffectModelDrawMgr* getEffectModelDrawMgr() const { return mFx.mEffectModelDrawMgr; }

    /// Number of views this scene is drawn for.
    u32 getNumViews() const { return mViews.size(); }

    /// True once the scene has finished initializing.
    bool isPrepared() const { return (mStateFlags & 1) != 0; }
    f32 getFadeValue() const { return mFadeValue; }
    /// True while a layer is bound to the scene.
    bool isBoundLayer() const { return (mFlags & 0x20) != 0; }

    /// Records that an environment set has been applied; clearQueue_ consumes the flag again.
    void setEnvSetApplied() { mFlags |= 2; }
    bool isEnvSetApplied() const { return (mDrawFlags & 2) != 0; }

    ModelSceneEnv& getEnv() { return mEnv; }
    const ModelSceneEnv& getEnv() const { return mEnv; }

    ModelSceneFx& getFx() { return mFx; }
    const ModelSceneFx& getFx() const { return mFx; }
    ModelSceneBuffer& getBuffer() { return mBuffer; }
    const ModelSceneBuffer& getBuffer() const { return mBuffer; }

    ModelSceneGI& getGI() { return mGI; }
    const ModelSceneGI& getGI() const { return mGI; }
    ModelSceneShadow& getShadow() { return mShadow; }
    const ModelSceneShadow& getShadow() const { return mShadow; }

    ModelScenePfx& getPfx() { return mPfx; }
    const ModelScenePfx& getPfx() const { return mPfx; }

private:
    friend class Layer3D;
    friend class Model;
    friend class ModelDynamicEnvInfo;
    friend class ModelMgr;
    friend class ModelSceneEnv;
    friend class ModelSceneEnv::AreaEnvGetter;
    friend class ParticleMgr;

    void planerReflectionCallback(const agl::lght::PlanarReflection::CallbackArg& arg) const;

    void bind_(Model* model);
    void unbind_(Model* model);

    void initialize_(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2);

    void bindEnv_();

    /// Binds \a layer to the first view it already renders or to the first free view, and returns
    /// the index of that view (-1 if \a layer is bound to no view and none is free).
    s32 add_(Layer3D* layer);
    /// Unbinds \a layer from the view it renders.
    void remove_(Layer3D* layer);

    void clearQueue_(bool param, bool flag);
    void calcModel_(sead::WorkerMgr* worker);
    void calcModelUnit_(sead::WorkerMgr* worker);
    void sortQueue_(sead::WorkerMgr* worker);
    void calcWorld_(sead::WorkerMgr* worker);
    void calcRenderView_(sead::WorkerMgr* worker);
    void calcDrawBackGround_(sead::WorkerMgr* worker);
    void calcGPU_(sead::WorkerMgr* worker);
    bool isBoundLayer_();
    void calcParticleGroupInfo();
    void calcFrame_(f32 frame_scale);

    void invokeCalcWorld_(s32 index);
    void invokeCalcRenderView_(s32 index, s32 view);
    void invokeCalcDrawBackGroundView_(s32 index, s32 view);
    /// Builds the render flags of \a context from the configuration and its screen buffer.
    u32 calcRenderFlags_(const ModelSceneContext& context) const;
    /// Fills the particle draw argument of the view \a view from the scene's configuration.
    void setParticleDrawArg_(s32 view);
    /// Calculates the camera area environment of \a context.
    void calcCameraAreaEnv_(ModelSceneContext* context);
    void calcView(agl::DrawContext* draw_context, s32 view, const agl::RenderBuffer& render_buffer,
                  bool param);
    void calcViewGPU(s32 view);
    void drawBackground(agl::DrawContext* draw_context, s32 view) const;
    void drawOpa(agl::DrawContext* draw_context, s32 view) const;
    void drawXlu(agl::DrawContext* draw_context, s32 view) const;
    void drawPostEffects(agl::DrawContext* draw_context, s32 view) const;
    void drawFinalImage(agl::DrawContext* draw_context, s32 view) const;
    /// True if the Z pre-pass of \a view is drawn with the selectable variant.
    bool isForceZPrePassEnabled(s32 view) const;
    void drawModelXluZPrePass(agl::DrawContext* draw_context, ModelSceneContext* context,
                              const agl::TextureData** texture) const;
    void releaseTexture_(agl::DrawContext* draw_context, s32 view) const;

    /// Queues the jobs of one calculation step and runs them.
    /// \a type selects the job kind, \a num is the number of arguments of that kind and
    /// \a first_job is the index of the first free job entry; 0 starts a new frame and therefore
    /// clears the job queue.
    void calc(sead::WorkerMgr* worker, u32 type, u32 num, u32 first_job);

    /// The render context of each view the scene is drawn for.
    sead::Buffer<ModelSceneContext> mViews;  // 0x108
    ModelSceneConfig* mConfig;               // 0x118
    /// The components the scene is built from.
    sead::PtrArray<ModelSceneComponent> mComponents;  // 0x120
    ModelSceneEnv mEnv;                               // 0x130
    ModelSceneAreaEnv mAreaEnv;                       // 0x1288
    ModelSceneShadow mShadow;                         // 0x19c8
    ModelScenePfx mPfx;                               // 0x3190
    ModelSceneFx mFx;                                 // 0x3478
    ModelSceneBuffer mBuffer;                         // 0x3778
    ModelSceneGI mGI;                                 // 0x4ea0
    ModelJobQueue mJobQueue;                          // 0x5550
    ModelSceneDebug* mDebug;                          // 0x56c0
    ModelSceneStatistics* mStatistics;                // 0x56c8
    Model* mModel;                                    // 0x56d0
    ModelNW* mSceneMaterialModel;                     // 0x56d8
    agl::env::EnvObjMgr mEnvObjMgr;                   // 0x56e0
    agl::env::EnvObjSetMgr mEnvObjSetMgr;             // 0x5b70
    IModelScenePassCallback* mPassCallback;           // 0x5d78
    /// Flags. clearQueue_ (bit 8) and the environment set code (bit 1) access the word as a
    /// whole, while the draw and state queries read the individual bytes.
    union {
        u32 mFlags;  // 0x5d80
        struct {
            /// Rendering request flags; bit 0 is tested by clearQueue_, bit 5 is set while a layer
            /// is bound.
            u8 mDrawFlags;  // 0x5d80
            /// Scene state flags: bit 0 is set once prepared.
            u8 mStateFlags;  // 0x5d81
            u8 _5d82[0x2];   // 0x5d82
        };
    };
    /// Rendering flags; bit 3 is set while the render buffers are recalculated.
    u32 mRenderFlags;  // 0x5d84
    /// Feature flags; bit 0 enables bloom, bit 1 is debug related.
    u8 mFeatureFlags;                                        // 0x5d88
    u8 _5d89[0x3];                                           // 0x5d89
    u32 mOptionFlags;                                        // 0x5d8c
    s32 mLastViewIndex;                                      // 0x5d90
    u32 mFrameMask;                                          // 0x5d94
    u32 mPassTextureBit;                                     // 0x5d98
    u8 mEnvToggle;                                           // 0x5d9c
    u8 mEnvToggleIndex;                                      // 0x5d9d
    u8 _5d9e[0x2];                                           // 0x5d9e
    f32 mFadeScale;                                          // 0x5da0
    f32 mFadeValue;                                          // 0x5da4
    SnapshotTextureMgr* mSnapshotTextureMgr;                 // 0x5da8
    agl::cull::OcclusionQueryDrawer* mOcclusionQueryDrawer;  // 0x5db0
    ParticleScene* mParticleScene;                           // 0x5db8
    u8 _5dc0[0x8];                                           // 0x5dc0
    sead::FixedSizeJQ mFrameJQ;                              // 0x5dc8
    sead::Buffer<Job> mJobs;                                 // 0x5e68
    GPUStressAnalyzer* mGPUStressAnalyzer;                   // 0x5e78
    sead::CriticalSection mModelListCS;                      // 0x5e80
    sead::CriticalSection mLayerListCS;                      // 0x5ec0
    FrameTimer mFrameTimers[4];                              // 0x5f00
};
KSYS_CHECK_SIZE_NX150(ModelScene, 0x5f20);

}  // namespace gsys
