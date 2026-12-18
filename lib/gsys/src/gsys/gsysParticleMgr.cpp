#include "gsys/gsysParticleMgr.h"

#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>
#include <nn/os.h>
#include <nn/vfx/vfx_System.h>
#include <prim/seadTypedBitFlag.h>

#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleScene.h"
#include "gsys/gsysParticleSystemCoreState.h"
#include "gsys/gsysParticleSystemStateLayout.h"

namespace gsys {

namespace {

/// The index of the per-core arrays of the particle manager for the id of a core.
constexpr s32 sCoreIndexTable[ParticleMgr::cNumCores] = {0, 1, 2};

/// Overrides the calculation scale of every particle group when it is not negative.
f32 sCalcScaleOverride = -1.0f;

/// The emitter set flag bits of the particle system that ParticleMgr::preCalc() tests on their
/// own: the flags the SDK sets while it is still sorting the particles of the group.
constexpr u32 cEmitterSetSortedMask = ~0xc18u;
/// The emitter set flag bits of the second byte of the flags.
constexpr u8 cEmitterSetFlaggedMask = 0xc;

}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(ParticleMgr)

// NON_MATCHING: only register allocation, instruction selection and the loop induction form
// differ: the core index is spilled to a different stack slot and loaded with a sign-extending
// load, the group loop counts down to its trip count instead of comparing the group index, the
// group index is compared and passed without masking it to a byte, and the group info address is
// computed once per group instead of per access. The operations and the control flow are
// identical (716 vs 696 bytes).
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

    const s32 core_index = sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];

    for (s32 group = mFirstCalcGroup; group < cNumGroups; ++group) {
        const s32 word = group >> 5;
        const u32 bit = 1u << (group & 0x1f);
        if ((mMainThreadGroupMask[word] & bit) == 0)
            continue;

        // The groups that are not drawn, and the groups that a partial pause freezes, are
        // calculated with a zero scale so that their particles stay where they are.
        const bool is_advancing =
            (mParticleGroupMask[word] & bit) != 0 &&
            (mPauseType != PauseType::PartiallyPaused || (mPausedGroupMask[word] & bit) != 0);

        // Group 0x3f holds the emitters of the model scene. It is only calculated when the
        // particle system has its emitter set, and it is frozen while the model scene is.
        const bool is_model_group = group == 0x3f;
        const ParticleSystemStateLayout* state =
            reinterpret_cast<const ParticleSystemStateLayout*>(mPtclSystem);

        if (!is_advancing) {
            if (!is_model_group) {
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

            if (!is_model_group) {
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
        for (u16& draw_info : info.mCoreDrawInfo)
            draw_info = 0;

        const ParticleSystemLayout* layout =
            reinterpret_cast<const ParticleSystemLayout*>(mPtclSystem);
        for (s32 i = 0; i < layout->mCoreStates.size(); ++i) {
            const ParticleSystemCoreState* core = layout->mCoreStates.unsafeGet(i);
            if (core->mGroupStates[group].mBytes.mEmitterSetFlagsHigh & cEmitterSetFlaggedMask) {
                info.mCoreDrawInfo[core_index] |= DrawInfo_Flags;
                break;
            }
        }

        layout = reinterpret_cast<const ParticleSystemLayout*>(mPtclSystem);
        for (s32 i = 0; i < layout->mCoreStates.size(); ++i) {
            const ParticleSystemCoreState* core = layout->mCoreStates.unsafeGet(i);
            if (core->mGroupStates[group].mEmitterSetFlags & cEmitterSetSortedMask) {
                info.mCoreDrawInfo[core_index] |= DrawInfo_Particles;
                break;
            }
        }
    }
}

// NON_MATCHING: only the stack slot of the core id temporary, the width of the core index table
// load (sign-extending instead of zero-extending) and the order of the two stores that reset the
// emitter job differ. Everything else is identical (452 vs 448 bytes).
void ParticleMgr::calcStep4(sead::WorkerMgr* worker) {
    // The frame's emitter calculation is skipped when the game calculates the emitters itself or
    // when the frame is skipped altogether.
    if (mFlags.isAnyOn({Flag::SkipFrame, Flag::ManualCalc}))
        return;

    s32 core_index = sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];

    // The whole emitter calculation is measured as time kind 1.
    if (!mCoreTimeSuspended[core_index]) {
        mCoreTimeKind[core_index] = 1;
        mCoreStartTick[core_index] = nn::os::GetSystemTick().GetInt64Value();
    }

    if (worker != nullptr && mFlags.isOn(Flag::WorkerCalc)) {
        mEmitterJobQueue.clear();
        mEmitterJobQueue.setGranularity(1);

        mEmitterJob.mTimingKind = 0;
        mEmitterJob.mUserData = 0;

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
