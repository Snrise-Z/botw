#include "gsys/gsysParticleMgr.h"

#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>
#include <nn/os.h>
#include <nn/vfx/vfx_System.h>
#include <prim/seadTypedBitFlag.h>

#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleScene.h"
#include "gsys/gsysParticleSystemCoreState.h"

namespace gsys {

/// Overrides the calculation scale of every particle group when it is not negative.
f32 sCalcScaleOverride = -1.0f;

namespace {

/// The index of the per-core arrays of the particle manager for the id of a core.
constexpr u32 sCoreIndexTable[ParticleMgr::cNumCores] = {0, 1, 2};

/// The emitter set flag bits the particle manager tests in the first word of the group state of a
/// core. Only this test is known; what the SDK puts in these bits is unknown.
constexpr u32 cEmitterSetFlagMask = ~0xc18u;
/// The emitter set flag bits the particle manager tests in the second byte of the first word of
/// the group state of a core. Only this test is known; what the SDK puts in these bits is
/// unknown.
constexpr u8 cEmitterSetHighFlagMask = 0xc;

}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(ParticleMgr)

// NON_MATCHING: codegen only (748 vs 696 bytes). The core index is spilled to a different stack
// slot, and this code counts the group loop down to a trip count instead of comparing the group
// index as the original does. The original truncates the group index to a byte before it is
// compared with group 0x3f and before it is passed to Calculate, while this code keeps the full
// s32. The scale override is tested with a different float branch instruction, and the group info
// and model scene freeze flag offsets are formed in registers instead of being folded into the
// memory operands. The operations, the order of the calls and the control flow are the same.
void ParticleMgr::preCalc(PauseType pause_type, bool param) {
    mPauseType = pause_type;

    // The particle system is only advanced while the game is not fully paused.
    if (pause_type == PauseType::Running || pause_type == PauseType::PartiallyPaused) {
        mPtclSystem->BeginFrame();
        mFlags.reset(Flag::ComputeShaders);
        if (param)
            mPtclSystem->SwapBuffer();
    }

    mSwapBuffer = param;

    // A paused game does not calculate any particle group.
    switch (pause_type) {
    case PauseType::Running:
    case PauseType::PartiallyPaused:
        mFirstCalcGroup = 0;
        break;
    case PauseType::Paused:
        mFirstCalcGroup = cNumGroups;
        break;
    }

    const u32 core_index = sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];

    for (s32 group = mFirstCalcGroup; group < cNumGroups; ++group) {
        const s32 word = group >> 5;
        const u32 bit = 1u << (group & 0x1f);
        if ((mMainThreadGroupMask[word] & bit) == 0)
            continue;

        // The groups that are not drawn, and the groups that a partial pause freezes, are
        // calculated with a zero scale so that their particles stay where they are.
        const bool is_advancing =
            (mParticleGroupMask[word] & bit) != 0 &&
            (mPauseType != PauseType::PartiallyPaused || (mPausedGroupMask[word] & bit) == 0);

        const ParticleSystemLayout* state =
            reinterpret_cast<const ParticleSystemLayout*>(mPtclSystem);

        // Group 0x3f holds the emitters of the model scene. It is only calculated when the
        // particle system has its emitter set, and it is frozen while the model scene is.
        if (!is_advancing) {
            if (group != 0x3f) {
                mPtclSystem->Calculate(group, 0.0f, static_cast<nn::vfx::BufferSwapMode>(0));
            } else if (state->mModelEmitterSet != nullptr) {
                if (state->mFreezeModelEmitterSet) {
                    mPtclSystem->Calculate(group, 0.0f, static_cast<nn::vfx::BufferSwapMode>(0));
                } else {
                    mPtclSystem->Calculate(group, 0.0f, static_cast<nn::vfx::BufferSwapMode>(1));
                }
            }
        } else {
            f32 scale = sCalcScaleOverride;
            if (scale < 0.0f)
                scale = mGroupScales[group];

            if (group != 0x3f) {
                mPtclSystem->Calculate(group, scale,
                                       static_cast<nn::vfx::BufferSwapMode>(mSwapBuffer));
            } else if (state->mModelEmitterSet != nullptr) {
                if (state->mFreezeModelEmitterSet) {
                    mPtclSystem->Calculate(group, 0.0f, static_cast<nn::vfx::BufferSwapMode>(0));
                } else {
                    mPtclSystem->Calculate(group, scale, static_cast<nn::vfx::BufferSwapMode>(1));
                }
            }
        }

        // Record what the particle system found for the group in the state of every core.
        GroupInfo& info = mGroupInfo[group];
        for (ParticleDrawInfo& draw_info : info.mCoreDrawInfo)
            draw_info = static_cast<ParticleDrawInfo>(0);

        const ParticleSystemLayout* layout =
            reinterpret_cast<const ParticleSystemLayout*>(mPtclSystem);
        for (s32 i = 0; i < layout->mCoreStates.size(); ++i) {
            const ParticleSystemCoreState* core = layout->mCoreStates.unsafeGet(i);
            if (core->mGroupStates[group].mBytes.mEmitterSetFlagsHigh & cEmitterSetHighFlagMask) {
                info.mCoreDrawInfo[core_index] = static_cast<ParticleDrawInfo>(
                    info.mCoreDrawInfo[core_index] | ParticleDrawInfo_Flags);
                break;
            }
        }

        layout = reinterpret_cast<const ParticleSystemLayout*>(mPtclSystem);
        for (s32 i = 0; i < layout->mCoreStates.size(); ++i) {
            const ParticleSystemCoreState* core = layout->mCoreStates.unsafeGet(i);
            if (core->mGroupStates[group].mEmitterSetFlags & cEmitterSetFlagMask) {
                info.mCoreDrawInfo[core_index] = static_cast<ParticleDrawInfo>(
                    info.mCoreDrawInfo[core_index] | ParticleDrawInfo_Particles);
                break;
            }
        }
    }
}

// NON_MATCHING: the only difference is the stack slot the two core id temporaries are spilled to;
// the size is the same as the original (448 bytes).
void ParticleMgr::calcStep4(sead::WorkerMgr* worker) {
    // The frame's emitter calculation is skipped when the game calculates the emitters itself or
    // when the frame is skipped altogether.
    if (mFlags.isAnyOn({Flag::SkipFrame, Flag::ManualCalc}))
        return;

    u32 core_index = sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];

    // The whole emitter calculation is measured as time kind 1.
    if (!mCoreTimeSuspended[core_index]) {
        mCoreTimeKind[core_index] = 1;
        mCoreStartTick[core_index] = nn::os::GetSystemTick().GetInt64Value();
    }

    if (worker != nullptr && mFlags.isOn(Flag::WorkerCalc)) {
        mEmitterJobQueue.clear();
        mEmitterJobQueue.setGranularity(1);

        mEmitterJob.mUserData = 0;
        mEmitterJob.mTimingKind = 0;

        mEmitterJobQueue.enque(&mEmitterJob);

        const sead::CoreIdMask cores{sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2};
        worker->pushJobQueue("ParticleMgr::_pushCalcEmitterJob", &mEmitterJobQueue, cores,
                             sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);
    }

    core_index = sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];
    if (!mCoreTimeSuspended[core_index]) {
        const u64 tick = nn::os::GetSystemTick().GetInt64Value();
        const s32 kind = mCoreTimeKind[core_index];
        mCoreTimes[kind] += tick - mCoreStartTick[core_index];
        mCoreTimeKind[core_index] = -1;
    }
}

void ParticleMgr::manualCalcEmitter() {
    mEmitterJob.mUserData = 0;
    mEmitterJob.mTimingKind = 0;
    mEmitterJob.invoke();
}

}  // namespace gsys
