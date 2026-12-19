#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <mc/seadJob.h>
#include <mc/seadJobQueue.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <ptcl/seadIPtclModelEnumerator.h>
#include <ptcl/seadPtclHeap.h>

#include <ptcl/seadPtclSystem.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysParticleSystemLayout.h"

namespace agl {
class DrawContext;
class TextureSampler;
}  // namespace agl

namespace sead {
class Heap;
class TextWriter;
class WorkerMgr;
}  // namespace sead

namespace nn::vfx {
class System;
struct DrawEmitterProfilerArg;
}  // namespace nn::vfx

namespace gsys {

class ParticleCS;
class ParticleDrawArg;
class ParticleScene;

/// The draw information ParticleMgr::preCalc() leaves in the group info of a core; the masks
/// ParticleMgr::isEnableDrawInfo() tests it with. A pass checks the particles bit to draw the
/// group in its indirect pass.
enum ParticleDrawInfo : u16 {
    /// Some core's particle system state holds particles of the group.
    ParticleDrawInfo_Particles = 1 << 0,
    /// Some core's particle system state holds emitter set flags of the group.
    ParticleDrawInfo_Flags = 1 << 1,

    /// The particle bit as the pass that draws the group indirectly names it.
    ParticleDrawInfo_Indirect = ParticleDrawInfo_Particles,
};

/// Manages the particles of every effect in the game.
///
/// The manager owns the particle system, splits the calculation of the particle groups between
/// the main thread and a worker job, and keeps the per-group information that is needed to
/// calculate and draw the particles.
class ParticleMgr : public sead::ptcl::IPtclModelEnumerator {
    SEAD_SINGLETON_DISPOSER(ParticleMgr)

public:
    /// A view over the option flags at the start of the SDK's nn::vfx::System, which its header
    /// only models as opaque bytes.
    struct VfxSystemFlags {
        /// The unmodelled bytes that precede the flags this class reads.
        u8 mUnmodelled[0x35];
        /// Whether the emitters are calculated in batches with stream out.
        bool mEnableBatchProcessStreamOut;
    };

    /// The number of particle groups; group 0x3f holds the emitters of the model scene.
    static constexpr s32 cNumGroups = 0x40;
    /// The number of cores the particle manager accumulates the calculation times of.
    static constexpr s32 cNumCores = 3;
    /// The number of calculation step categories the particle manager measures.
    static constexpr s32 cNumTimeKinds = 10;

    ParticleMgr();
    virtual ~ParticleMgr();

    /// Creates the particles' heaps, the ptcl system and its work buffers.
    void initialize(void* work, sead::Heap* heap, sead::Heap* heap2, u32 gpu_particle_heap_size,
                    u32 effect_model_heap_size, u32 ptcl_emit_callback_heap_size,
                    bool enable_particle_linear_depth, bool enable_batch_process_stream_out);

    nn::vfx::System* getNnVfxSystem() const { return mPtclSystem; }

    /// True if the particle system calculates its emitters in batches with stream out.
    bool isBatchProcessStreamOutEnabled() const {
        return reinterpret_cast<const VfxSystemFlags*>(mPtclSystem)->mEnableBatchProcessStreamOut;
    }

    /// True if the given particle groups have to be drawn for the given pass mask.
    bool isNeedDraw(const s32* groups, s32 count, u32 mask) const;
    /// True if the draw info of the given particle groups matches \a info.
    bool isEnableDrawInfo(const s32* groups, s32 count, ParticleDrawInfo info) const;
    /// Draws the given particle groups.
    void drawList(agl::DrawContext* draw_context, const s32* groups, s32 count, u32 mask,
                  const ParticleDrawArg* arg, bool param);

    /// Draws how much of a frame the particle calculation and the particle draw of the previous
    /// frame took, as percentages of a frame at 60 fps.
    void drawCpuLoadMin(sead::TextWriter* writer);

    /// The callback the particle system calls for every emitter it draws while a draw list is
    /// drawn: it sets up the draw parameter of the core and draws the emitter.
    static void drawEmitter(nn::vfx::DrawEmitterProfilerArg& arg);

    /// Runs the stream out calculation of the emitters of the given draw argument.
    void BatchCalculationStreamOutEmitter(agl::DrawContext* draw_context,
                                          const ParticleDrawArg* arg, u32 param);

    /// Binds the texture and sampler of \a sampler to the descriptor slots of the vertex, pixel
    /// and compute stages of the custom shader the particles are drawn with.
    static void BindCustomShaderTexture(agl::DrawContext* draw_context, int index,
                                        const agl::TextureSampler* sampler);

    /// Sets the channel write mask of the render targets the custom shader draws into:
    /// render target i writes the red, green, blue and alpha channels of the four bits at
    /// position i in \a mask.
    static void setColorMask(agl::DrawContext* draw_context, u32 mask);

    /// The render flags of the particle system.
    enum class Flag : u32 {
        /// The emitter groups are calculated by the worker job that calcStep4() enqueues instead
        /// of by the main thread.
        WorkerCalc = 1 << 0,
        /// The model enumeration counts the models whose layer is drawn on display 1. No
        /// decompiled code sets it.
        EnumerateDisplay1 = 1 << 3,
        /// The model enumeration counts the models whose layer is drawn on display 0. No
        /// decompiled code sets it.
        EnumerateDisplay0 = 1 << 4,
        /// The particle system enumerates the models of the model scene. No decompiled code sets
        /// it.
        EnumerateModels = 1 << 5,
        /// The particle calculation and the particle draw lists of the frame are skipped.
        SkipFrame = 1 << 6,
        /// The water effect is rendered with a compute shader.
        WaterCS = 1 << 8,
        /// The particle draw lists of the frame are not drawn.
        SkipDraw = 1 << 9,
        /// The metaball effect is rendered with a compute shader.
        MetaballCS = 1 << 10,
        /// Flag bits whose meaning is unknown: no decompiled code reads or sets them, preCalc()
        /// only clears them together with the water and metaball compute shader flags.
        UnknownClearedFlags = (1 << 11) | (1 << 12),
        /// The particle draw argument takes its textures from the per-pass screen buffer data.
        PerPassTextures = 1 << 16,
        /// The emitters are calculated by ksys::CalcParticleAndBaseProcMgr from the game's
        /// calculation instead of by the frame's step4.
        ManualCalc = 1 << 17,
        /// The alpha-tested particle shader is replaced by the normal one.
        NoAlphaTestShader = 1 << 20,

        /// The flags that preCalc() clears every frame.
        ComputeShaders = WaterCS | MetaballCS | UnknownClearedFlags,
    };

    void clearGroupInfo();
    /// Records that @a scene uses the particle group @a group.
    void addGroupInfo(s32 group, ParticleScene* scene);

    /// How the particle system reacts to the pause state of the current frame.
    enum class PauseType : s32 {
        /// The game is running: every group that is drawn is calculated.
        Running = 0,
        /// The game is paused, but the groups that the pause does not stop are still calculated.
        PartiallyPaused = 1,
        /// The game is paused: the emitter groups are not calculated this frame.
        Paused = 2,
    };

    /// Prepares the particle system for the frame. `pause_type` is the previous frame's pause
    /// state and `param` tells the system to calculate the next buffer.
    void preCalc(PauseType pause_type, bool param);

    /// Calculates the emitter groups the main thread did not calculate, on the worker manager.
    void calcStep4(sead::WorkerMgr* worker);

    /// Calculates the emitter groups on the calling thread.
    void manualCalcEmitter();

    u32 getNumModel() override;
    sead::SafeString getModelName(s32) override;
    u32 getNumBone(const sead::SafeString&) override;
    sead::SafeString getBoneName(const sead::SafeString&, s32) override;
    void getBoneMtx(sead::Matrix34f*, const sead::SafeString&, s32) override;
    void getModelRootMtx(sead::Matrix34f*, const sead::SafeString&) override;

    /// A job that calculates the emitter groups of the particles.
    class ParticleCalcJob : public sead::Job {
    public:
        void invoke() override;

    private:
        friend class ParticleMgr;

        /// The particle manager the job calculates the emitter groups of.
        /* 0x18 */ ParticleMgr* mMgr;
        /// The timing category of the job; only the job with category 0 calculates the emitter
        /// groups.
        /* 0x20 */ s32 mTimingKind;
        /// Reset before the job is enqueued; invoke() does not read it.
        /* 0x28 */ u64 mUserData;
    };

private:
    friend class ParticleCS;
    friend class ModelSceneContext;
    friend class ParticleDrawArg;

    /// The scenes and the calculation state of one particle group.
    struct GroupInfo {
        /// The scenes that use the group.
        /* 0x00 */ ParticleScene* mScenes[8];
        /// The number of scenes that use the group.
        /* 0x40 */ s32 mSceneCount;
        /// The draw information of the group per core.
        /* 0x44 */ ParticleDrawInfo mCoreDrawInfo[cNumCores];
    };
    KSYS_CHECK_SIZE_NX150(GroupInfo, 0x50);

    /* 0x0028 */ sead::ptcl::PtclSystem* mPtclSystem;
    /* 0x0030 */ u8 _30[0x58 - 0x30];
    /// The particle groups the game has added to a draw argument, as a bit set.
    /* 0x0058 */ u32 mParticleGroupMask[2];
    /// The particle groups that are frozen with a zero scale while the game is partially paused,
    /// as a bit set; the groups whose bit is clear keep their own calculation scale.
    /* 0x0060 */ u32 mPausedGroupMask[2];
    /// The particle groups that preCalc() calculates on the main thread, as a bit set.
    /* 0x0068 */ u32 mMainThreadGroupMask[2];
    /// The draw arguments of the views of the current frame.
    /* 0x0070 */ ParticleDrawArg* mDrawArgs[3];
    /// The index of the first particle group preCalc() calculates; 0x40 if the game is paused.
    /* 0x0088 */ s32 mFirstCalcGroup;
    /// The pause state of the previous frame.
    /* 0x008c */ PauseType mPauseType;
    /// Whether the placement data of the groups has already been fixed for this frame.
    /* 0x0090 */ bool mGroupInfoFixed;
    /// Whether the particle system calculates the next buffer of the emitter sets.
    /* 0x0091 */ bool mSwapBuffer;
    /// The job queue of the particle calculation jobs.
    /* 0x0098 */ sead::FixedSizeJQ mCalcJobQueue;
    /// The jobs that the particle manager can hand to a worker manager.
    /* 0x0138 */ ParticleCalcJob mCalcJobs[1024];
    /// The job queue that holds the single emitter job.
    /* 0xc138 */ sead::FixedSizeJQ mEmitterJobQueue;
    /// The job preCalc() and calcStep4() enqueue to calculate the emitter groups.
    /* 0xc1d8 */ ParticleCalcJob mEmitterJob;
    /// The calculation scale of every particle group.
    /* 0xc208 */ sead::SafeArray<f32, cNumGroups> mGroupScales;
    /// The calculation time of every time kind of this frame.
    /* 0xc308 */ u64 mCoreTimes[cNumTimeKinds];
    /// The calculation time of every time kind of the previous frame.
    /* 0xc358 */ u64 mPrevCoreTimes[cNumTimeKinds];
    /// The tick at which the running calculation step of the core started.
    /* 0xc3a8 */ u64 mCoreStartTick[cNumCores];
    /// The time kind the running calculation step of the core is measured as; -1 when idle.
    /* 0xc3c0 */ s32 mCoreTimeKind[cNumCores];
    /// Whether the calculation time of the core is not measured, because a measurement is already
    /// running around the current call.
    /* 0xc3cc */ bool mCoreTimeSuspended[cNumCores];
    /// The information of every particle group.
    /* 0xc3d0 */ GroupInfo mGroupInfo[cNumGroups];
    /* 0xd7d0 */ sead::TypedBitFlag<Flag, u32> mFlags;
    /* 0xd7d4 */ u8 _d7d4[0xd7d8 - 0xd7d4];
    /// The names of the particle shader's textures; no decompiled code reads them yet.
    /* 0xd7d8 */ sead::SafeString mShaderTextureName0;
    /* 0xd7e8 */ sead::SafeString mShaderTextureName1;
    /* 0xd7f8 */ sead::SafeString mShaderTextureName2;
    /// Only written by the constructor; no decompiled code reads it yet.
    /* 0xd808 */ u32 mNumShaderTextures;
    /// The heap adapters that the particle system allocates with.
    /* 0xd810 */ sead::ptcl::Heap mSystemHeap;
    /* 0xd820 */ sead::ptcl::Heap mGpuParticleHeapAdapter;
    /// A callback that is called before the draw lists are drawn, if it is set.
    /* 0xd830 */ void (*mDrawCallback)(nn::vfx::System*, const ParticleDrawArg*);
    /// Only written by the constructor; no decompiled code reads it yet.
    /* 0xd838 */ f32 mDrawInfoDistances[2];
};
KSYS_CHECK_SIZE_NX150(ParticleMgr, 0xd840);

}  // namespace gsys
