#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadTypedBitFlag.h>
#include <ptcl/seadIPtclModelEnumerator.h>

#include <ptcl/seadPtclSystem.h>

namespace agl {
class DrawContext;
}

namespace gsys {

class ParticleCS;
class ParticleDrawArg;
class ParticleScene;

/// The particle draw info bits that a pass checks for. Only bit 0 is used by the decompiled code.
enum class ParticleDrawInfo : u32 {
    Indirect = 1 << 0,
};

/// Manages the particles of every effect in the game.
///
/// Only the members used by the effect resource manager are modelled so far; the rest of the class
/// is not decompiled yet.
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
                  const ParticleDrawArg* arg, bool param) const;

    /// Runs the stream out calculation of the emitters of the given draw argument.
    void BatchCalculationStreamOutEmitter(agl::DrawContext* draw_context,
                                          const ParticleDrawArg* arg, u32 param);

    /// The render flags of the particle system.
    enum class Flag : u32 {
        /// The water effect is rendered with a compute shader.
        WaterCS = 1 << 8,
        /// The metaball effect is rendered with a compute shader.
        MetaballCS = 1 << 10,
        /// The particle draw argument takes its textures from the per-pass screen buffer data.
        PerPassTextures = 1 << 16,
        /// The alpha-tested particle shader is replaced by the normal one.
        NoAlphaTestShader = 1 << 20,
    };

    void clearGroupInfo();
    /// Records that @a scene uses the particle group @a group.
    void addGroupInfo(s32 group, ParticleScene* scene);

    /// How the particle system reacts to the pause state of the current frame.
    enum class PauseType : s32;

    /// Prepares the particle system for the frame. `pause_type` is the previous frame's pause
    /// state and `param` tells the system to swap its buffers.
    void preCalc(PauseType pause_type, bool param);

    u32 getNumModel() override;
    sead::SafeString getModelName(s32) override;
    u32 getNumBone(const sead::SafeString&) override;
    sead::SafeString getBoneName(const sead::SafeString&, s32) override;
    void getBoneMtx(sead::Matrix34f*, const sead::SafeString&, s32) override;
    void getModelRootMtx(sead::Matrix34f*, const sead::SafeString&) override;

private:
    friend class ParticleCS;
    friend class ModelSceneContext;
    friend class ParticleDrawArg;

    /* 0x0028 */ sead::ptcl::PtclSystem* mPtclSystem;
    /* 0x0030 */ u8 _30[0x58 - 0x30];
    /// The particle groups the game has added to a draw argument, as a bit set.
    /* 0x0058 */ u32 mParticleGroupMask[2];
    /* 0x0060 */ u8 _60[0xd7d0 - 0x60];
    /* 0xd7d0 */ sead::TypedBitFlag<Flag, u32> mFlags;
    /* 0xd7d4 */ u8 _d7d4[0xd840 - 0xd7d4];
};

}  // namespace gsys
