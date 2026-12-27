#include "gsys/gsysParticleMgr.h"

#include <gfx/seadTextWriter.h>
#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/os.h>
#include <nn/vfx/vfx_System.h>
#include <nvn/nvn.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <prim/seadTypedBitFlag.h>
#include <time/seadTickSpan.h>

#include <cstring>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/gsysLayer3D.h"
#include "common/aglDrawContext.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysParticleCS.h"
#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleEmitterDrawParameter.h"
#include "gsys/gsysParticleEmitterProfilerArg.h"
#include "gsys/gsysParticleScene.h"
#include "gsys/gsysParticleSystemCoreState.h"

namespace gsys {

/// Selects the shader type of the particle draw lists that are drawn with the normal shader type;
/// values outside 0 to 2 are ignored.
KSYS_VISIBILITY_HIDDEN s32 sShaderTypeOverride = -1;

/// The time kind that measures the draw step; the kinds before it measure the calculation steps.
constexpr s32 cDrawTimeKind = ParticleMgr::cNumTimeKinds - 1;

/// Overrides the calculation scale of every particle group when it is not negative.
f32 sCalcScaleOverride = -1.0f;

namespace {

/// The index of the per-core arrays of the particle manager for the id of a core.
constexpr u32 sCoreIndexTable[ParticleMgr::cNumCores] = {0, 1, 2};

/// Returns the per-core render state of the particle system for the given core.
ParticleSystemCoreState* getCoreState(nn::vfx::System* system, s32 core) {
    return reinterpret_cast<ParticleSystemCoreState*>(system->mCoreStates) + core;
}

/// Returns the per-core render state of the particle system for the given core.
const ParticleSystemCoreState* getCoreState(const nn::vfx::System* system, s32 core) {
    return reinterpret_cast<const ParticleSystemCoreState*>(system->mCoreStates) + core;
}

/// Returns the per-core draw parameters of the particle system.
ParticleEmitterDrawParameter* getCoreDrawParameters(nn::vfx::System* system) {
    return reinterpret_cast<ParticleEmitterDrawParameter*>(system->mCoreDrawParameters);
}

/// The emitter set flag bits the particle manager tests in the first word of the group state of a
/// core. Only this test is known; what the SDK puts in these bits is unknown.
constexpr u32 cEmitterSetFlagMask = ~0xc18u;
/// The emitter set flag bits the particle manager tests in the second byte of the first word of
/// the group state of a core. Only this test is known; what the SDK puts in these bits is
/// unknown.
constexpr u8 cEmitterSetHighFlagMask = 0xc;

/// The particle system's callback for drawing the emitters of a particle draw list: it fills the
/// draw parameter of the core an emitter is drawn on from the render state of the core and draws
/// the emitter.
// NON_MATCHING: codegen only (300 vs 300 bytes). In the two texture assignments the address of the
// core state is formed before the draw parameter address is loaded here, while the original loads
// both pointers first and then forms the addresses. The operations and the order of the stores are
// the same.
void drawEmitter(nn::vfx::DrawEmitterProfilerArg& profiler_arg) {
    const auto* const arg = reinterpret_cast<const ParticleEmitterProfilerArg*>(&profiler_arg);
    if (arg->mEmitter == nullptr)
        return;

    agl::DrawContext* const draw_context =
        static_cast<const ParticleDrawArg*>(arg->mUserData)->getDrawContext();
    const s32 core_id = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());

    nn::vfx::DrawParameterArg* draw_param = nullptr;
    nn::vfx::System* const system = arg->mSystem;
    if (system->GetCoreCount() > core_id) {
        getCoreDrawParameters(system)[core_id].mViewMask = getCoreState(system, core_id)->mViewMask;
        getCoreDrawParameters(system)[core_id].mShaderType =
            getCoreState(system, core_id)->mShaderType;
        getCoreDrawParameters(system)[core_id].mTexture0 = getCoreState(system, core_id)->mTexture0;
        getCoreDrawParameters(system)[core_id].mTexture1 = getCoreState(system, core_id)->mTexture1;

        // The particle system binds the emitter constant buffer of the core itself unless the game
        // has already bound it.
        const ParticleSystemCoreState* state = getCoreState(system, core_id);
        if (state->mEmitterConstantBufferBound) {
            getCoreDrawParameters(system)[core_id].mEmitterConstantBuffer = nullptr;
        } else {
            getCoreDrawParameters(system)[core_id].mEmitterConstantBuffer =
                &state->mEmitterConstantBufferAddress;
        }

        draw_param =
            reinterpret_cast<nn::vfx::DrawParameterArg*>(&getCoreDrawParameters(system)[core_id]);
    }

    arg->mSystem->DrawEmitter(draw_context->getCommandBuffer(), arg->mEmitter, true, arg->mUserData,
                              draw_param);
}

}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(ParticleMgr)

ParticleMgr::~ParticleMgr() {}

// NON_MATCHING: codegen only (736 vs 696 bytes). The core index is spilled to a different stack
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

        // Group 0x3f holds the emitters of the model scene. It is only calculated when the
        // particle system has its emitter set, and it is frozen while the model scene is.
        if (!is_advancing) {
            if (group != 0x3f) {
                mPtclSystem->Calculate(group, 0.0f, static_cast<nn::vfx::BufferSwapMode>(0));
            } else if (mPtclSystem->mModelEmitterSet != nullptr) {
                if (mPtclSystem->mFreezeModelEmitterSet) {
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
            } else if (mPtclSystem->mModelEmitterSet != nullptr) {
                if (mPtclSystem->mFreezeModelEmitterSet) {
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

        for (s32 i = 0; i < mPtclSystem->GetCoreCount(); ++i) {
            const ParticleSystemCoreState* core = getCoreState(mPtclSystem, i);
            if (core->mGroupStates[group].mBytes.mEmitterSetFlagsHigh & cEmitterSetHighFlagMask) {
                info.mCoreDrawInfo[core_index] = static_cast<ParticleDrawInfo>(
                    info.mCoreDrawInfo[core_index] | ParticleDrawInfo_Flags);
                break;
            }
        }

        for (s32 i = 0; i < mPtclSystem->GetCoreCount(); ++i) {
            const ParticleSystemCoreState* core = getCoreState(mPtclSystem, i);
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

// NON_MATCHING: the placement pass walks group pointers instead of counting indices, and the
// worker loop counts trips. The two pause paths share the model-group test and Calculate calls;
// this build also reuses the draw slot address across the two independent core scans.
void ParticleMgr::ParticleCalcJob::invoke() {
    ParticleMgr* timer = mMgr;
    const s32 timing_kind = mTimingKind;
    u32 time_core = sCoreIndexTable[s32(sead::CoreInfo::getCurrentCoreId())];
    if (!timer->mCoreTimeSuspended[time_core]) {
        timer->mCoreTimeKind[time_core] = timing_kind + 5;
        timer->mCoreStartTick[time_core] = nn::os::GetSystemTick().GetInt64Value();
    }

    const s32 core_id = s32(sead::CoreInfo::getCurrentCoreId());
    if (mTimingKind == 0 && mMgr->mFirstCalcGroup != cNumGroups) {
        if (!mMgr->mGroupInfoFixed) {
            for (const GroupInfo& info : mMgr->mGroupInfo) {
                for (s32 i = 0; i < info.mSceneCount; ++i)
                    info.mScenes[i]->clearPlacementData();
            }
        }

        // preCalc has already handled the groups assigned to the main thread.
        for (s32 group = mMgr->mFirstCalcGroup; group < cNumGroups; ++group) {
            ParticleMgr& mgr = *mMgr;
            const s32 word = group >> 5;
            const u32 bit = 1u << (group & 0x1f);
            if (mgr.mMainThreadGroupMask[word] & bit)
                continue;

            const bool advancing = (mgr.mParticleGroupMask[word] & bit) != 0 &&
                                   (mgr.mPauseType != PauseType::PartiallyPaused ||
                                    (mgr.mPausedGroupMask[word] & bit) == 0);
            f32 scale = 0.0f;
            if (advancing)
                scale = sCalcScaleOverride >= 0.0f ? sCalcScaleOverride : mgr.mGroupScales[group];

            // The model scene controls its own buffer swaps, even during a partial pause.
            const u8 group_id = u8(group);
            auto* system = mgr.mPtclSystem;
            if (group_id != 0x3f) {
                system->Calculate(
                    group_id, scale,
                    static_cast<nn::vfx::BufferSwapMode>(advancing && mgr.mSwapBuffer));
            } else if (system->mModelEmitterSet) {
                if (system->mFreezeModelEmitterSet)
                    system->Calculate(group_id, 0.0f, static_cast<nn::vfx::BufferSwapMode>(0));
                else
                    system->Calculate(group_id, scale, static_cast<nn::vfx::BufferSwapMode>(1));
            }

            for (auto& draw_info : mgr.mGroupInfo[group].mCoreDrawInfo)
                draw_info = static_cast<ParticleDrawInfo>(0);

            // Each worker records the union of the system cores' results in its own slot.
            auto& result = mMgr->mGroupInfo[group].mCoreDrawInfo[sCoreIndexTable[core_id]];
            for (s32 i = 0; i < mMgr->mPtclSystem->GetCoreCount(); ++i) {
                const auto& state = getCoreState(mMgr->mPtclSystem, i)->mGroupStates[group];
                if (state.mBytes.mEmitterSetFlagsHigh & cEmitterSetHighFlagMask) {
                    result = static_cast<ParticleDrawInfo>(result | ParticleDrawInfo_Flags);
                    break;
                }
            }
            for (s32 i = 0; i < mMgr->mPtclSystem->GetCoreCount(); ++i) {
                const auto& state = getCoreState(mMgr->mPtclSystem, i)->mGroupStates[group];
                if (state.mEmitterSetFlags & cEmitterSetFlagMask) {
                    result = static_cast<ParticleDrawInfo>(result | ParticleDrawInfo_Particles);
                    break;
                }
            }
        }
    }

    timer = mMgr;
    time_core = sCoreIndexTable[s32(sead::CoreInfo::getCurrentCoreId())];
    if (!timer->mCoreTimeSuspended[time_core]) {
        const u64 tick = nn::os::GetSystemTick().GetInt64Value();
        timer->mCoreTimes[timer->mCoreTimeKind[time_core]] +=
            tick - timer->mCoreStartTick[time_core];
        timer->mCoreTimeKind[time_core] = -1;
    }
}

namespace {

/// The display a layer is rendered on: the display that was forced for it, or its own display.
u8 getLayerDisplayType(const Layer3D* layer) {
    if (layer->mForcedDisplayType != 0xff)
        return layer->mForcedDisplayType;
    return layer->mDisplayType;
}

}  // namespace

void ParticleMgr::clearGroupInfo() {
    // A paused frame keeps the group info of the previous frame.
    if (mPauseType == PauseType::Paused)
        return;

    memset(mGroupInfo, 0, sizeof(mGroupInfo));
}

void ParticleMgr::addGroupInfo(s32 group, ParticleScene* scene) {
    GroupInfo& info = mGroupInfo[group];
    for (s32 i = 0; i < info.mSceneCount; ++i) {
        if (info.mScenes[i] == scene)
            return;
    }

    info.mScenes[info.mSceneCount++] = scene;
}

bool ParticleMgr::isEnableDrawInfo(const s32* groups, s32 count, ParticleDrawInfo info) const {
    for (s32 i = 0; i < count; ++i) {
        const GroupInfo& group_info = mGroupInfo[groups[i]];
        for (s32 core = 0; core < cNumCores; ++core) {
            if ((group_info.mCoreDrawInfo[core] & info) != 0)
                return true;
        }
    }

    // Group 0x3f holds the emitters of the model scene, which every pass draws.
    const GroupInfo& model_info = mGroupInfo[0x3f];
    for (s32 core = 0; core < cNumCores; ++core) {
        if ((model_info.mCoreDrawInfo[core] & info) != 0)
            return true;
    }
    return false;
}

// NON_MATCHING: codegen only (172 vs 164 bytes). This code tests the number of cores and loads the
// core state buffer once before the group loop, while the original reloads both for every group.
// The conditions, the order of the tests and the result are the same.
bool ParticleMgr::isNeedDraw(const s32* groups, s32 count, u32 mask) const {
    for (s32 i = 0; i < count; ++i) {
        const s32 group = groups[i];
        for (s32 core = 0; core < mPtclSystem->GetCoreCount(); ++core) {
            const ParticleSystemCoreState* state = getCoreState(mPtclSystem, core);
            if ((state->mGroupPassMask[group] & mask) != 0)
                return true;
        }
    }

    // Group 0x3f holds the emitters of the model scene, which every pass draws.
    for (s32 core = 0; core < mPtclSystem->GetCoreCount(); ++core) {
        const ParticleSystemCoreState* state = getCoreState(mPtclSystem, core);
        if ((state->mGroupPassMask[0x3f] & mask) != 0)
            return true;
    }
    return false;
}

void ParticleMgr::BatchCalculationStreamOutEmitter(agl::DrawContext* draw_context,
                                                   const ParticleDrawArg* arg, u32 param) {
    arg->mDrawContext = draw_context;

    mPtclSystem->beginRender(draw_context->getCommandBuffer(), arg->mProjectionMatrix,
                             arg->mViewMatrix, arg->mCameraPosition, arg->mNear, arg->mFar,
                             arg->mFrustumFovy);
    draw_context->changeShaderMode(agl::cShaderMode_UniformBlock,
                                   static_cast<agl::ShaderOptimizeType>(1));

    if (mDrawCallback != nullptr)
        mDrawCallback(mPtclSystem, arg);

    // The SDK takes the draw argument as an opaque pointer.
    mPtclSystem->BatchCalculationComputeShaderEmitter(draw_context->getCommandBuffer(),
                                                      const_cast<ParticleDrawArg*>(arg), param);
}

void ParticleMgr::setColorMask(agl::DrawContext* draw_context, u32 mask) {
    NVNcommandBuffer* command_buffer =
        draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;

    NVNchannelMaskState state;
    for (s32 i = 0; i < 8; ++i) {
        const u32 channel_mask = mask >> (i * 4);
        nvnChannelMaskStateSetChannelMask(&state, i, channel_mask & 1, (channel_mask >> 1) & 1,
                                          (channel_mask >> 2) & 1, (channel_mask >> 3) & 1);
    }

    nvnCommandBufferBindChannelMaskState(command_buffer, &state);
}

void ParticleMgr::BindCustomShaderTexture(agl::DrawContext* draw_context, int index,
                                          const agl::TextureSampler* sampler) {
    // The texture fields are protected in agl, so view the texture through an accessor.
    const auto* texture = static_cast<const agl::TextureDataAccessor*>(&sampler->getTextureData());
    texture->mTexture.setReference_();

    // The vendor nn::gfx header declares nn::gfx::DescriptorSlot's constructor out of line, while
    // the original inlines it into the invalid-value store, so build the slots through their data
    // and view them as descriptor slots.
    nn::gfx::DescriptorSlotData texture_slot_data;
    texture_slot_data.value = texture->mImageByteSize;

    nn::gfx::DescriptorSlotData sampler_slot_data = {static_cast<u64>(-1)};
    sampler->update();
    sampler_slot_data.value = static_cast<u32>(sampler->getSamplerId());

    const nn::gfx::DescriptorSlot& texture_slot =
        nn::gfx::DescriptorSlot::DataToAccessor(texture_slot_data);
    const nn::gfx::DescriptorSlot& sampler_slot =
        nn::gfx::DescriptorSlot::DataToAccessor(sampler_slot_data);

    // The SDK's TCommandBuffer forwards SetTextureAndSampler to this implementation inline; the
    // vendor header only declares the forwarder, so call the implementation directly.
    nn::gfx::detail::CommandBufferImpl<nn::gfx::ApiVariationNvn8>* command_buffer =
        draw_context->getCommandBuffer();
    command_buffer->SetTextureAndSampler(index, nn::gfx::ShaderStage_Vertex, texture_slot,
                                         sampler_slot);
    command_buffer->SetTextureAndSampler(index, nn::gfx::ShaderStage_Pixel, texture_slot,
                                         sampler_slot);
    command_buffer->SetTextureAndSampler(index, nn::gfx::ShaderStage_Compute, texture_slot,
                                         sampler_slot);
}

// NON_MATCHING: codegen only (352 vs 372 bytes). The counter, the scene views and the view offset
// are kept in different registers, and the view loop is compared against the view count instead of
// counted up to it, so the blocks of the loop are laid out in a different order. The conditions
// and the result are the same.
u32 ParticleMgr::getNumModel() {
    s32 num = 0;
    ModelMgr* model_mgr = ModelMgr::instance();
    model_mgr->mModelCalcCS.lock();
    for (Model& model : model_mgr->mModelCalcList) {
        if (!mFlags.isOn(Flag::EnumerateModels))
            continue;

        ModelScene* scene = model.getScene();
        if (scene == nullptr)
            continue;

        const s32 num_views = scene->mViews.size();
        for (s32 view = 0; view < num_views; ++view) {
            if ((model.getRenderedFlag() & (1u << view)) == 0)
                continue;

            scene = model.getScene();
            if (scene == nullptr)
                continue;

            const Layer3D* layer = scene->mViews[view].mLayer;
            if (layer == nullptr)
                continue;

            if ((mFlags.isOn(Flag::EnumerateDisplay1) && getLayerDisplayType(layer) == 1) ||
                (mFlags.isOn(Flag::EnumerateDisplay0) && getLayerDisplayType(layer) == 0))
                ++num;
        }
    }
    model_mgr->mModelCalcCS.unlock();
    return num;
}

// NON_MATCHING: codegen only (420 vs 432 bytes). The counter is spilled to the stack in the
// original and kept in a register here, the view loop is compared against the view count instead
// of counted up to it, and the result of a model name is written to the return slot after the
// lock is released here while the original writes it first and releases the lock last. The
// conditions, the returned strings and the result are the same.
sead::SafeString ParticleMgr::getModelName(s32 index) {
    s32 num = 0;
    ModelMgr* model_mgr = ModelMgr::instance();
    model_mgr->mModelCalcCS.lock();
    for (Model& model : model_mgr->mModelCalcList) {
        if (!mFlags.isOn(Flag::EnumerateModels))
            continue;

        ModelScene* scene = model.getScene();
        if (scene == nullptr)
            continue;

        const s32 num_views = scene->mViews.size();
        for (s32 view = 0; view < num_views; ++view) {
            if ((model.getRenderedFlag() & (1u << view)) == 0)
                continue;

            scene = model.getScene();
            if (scene == nullptr)
                continue;

            const Layer3D* layer = scene->mViews[view].mLayer;
            if (layer == nullptr)
                continue;

            if (!(mFlags.isOn(Flag::EnumerateDisplay1) && getLayerDisplayType(layer) == 1) &&
                !(mFlags.isOn(Flag::EnumerateDisplay0) && getLayerDisplayType(layer) == 0))
                continue;

            // The particle system identifies the single model it enumerates by an empty name.
            if (num == index) {
                model_mgr->mModelCalcCS.unlock();
                return sead::SafeString::cEmptyString;
            }
            ++num;
        }
    }
    model_mgr->mModelCalcCS.unlock();
    return sead::SafeString("Error");
}

// NON_MATCHING: codegen only. The original compares the name with sead::SafeString::cEmptyString
// with the two assurance calls of that comparison resolved away, because the empty string constant
// is a plain string whose assurance call does nothing; this code keeps those two calls. The
// comparison and its result are the same. The size is 356 bytes, against 324 in the original.
u32 ParticleMgr::getNumBone(const sead::SafeString& name) {
    u32 num_bone = 0;
    ModelMgr* model_mgr = ModelMgr::instance();
    model_mgr->mModelCalcCS.lock();
    for (Model& model : model_mgr->mModelCalcList) {
        if (sead::SafeString::cEmptyString == name) {
            num_bone = model.countBoneNum();
            break;
        }
    }
    model_mgr->mModelCalcCS.unlock();
    return num_bone;
}

// NON_MATCHING: codegen only. The original compares the name with sead::SafeString::cEmptyString
// with the two assurance calls of that comparison resolved away, because the empty string constant
// is a plain string whose assurance call does nothing; this code keeps those two calls. The
// comparison and its result are the same. The size is 588 bytes, against 548 in the original.
sead::SafeString ParticleMgr::getBoneName(const sead::SafeString& name, s32 index) {
    ModelMgr* model_mgr = ModelMgr::instance();
    model_mgr->mModelCalcCS.lock();
    for (Model& model : model_mgr->mModelCalcList) {
        if (sead::SafeString::cEmptyString != name)
            continue;

        s32 num_bone = 0;
        for (s32 i = 0; i < model.getUnits().size(); ++i) {
            ModelUnit* unit = model.getUnits()[i]->mModelUnit;
            // The bones of the units are numbered consecutively across the units of the model.
            s32 j = 0;
            for (; j < unit->getBoneNum(); ++j) {
                if (num_bone + j != index)
                    continue;

                const sead::SafeString bone_name = unit->getBoneName(j);
                model_mgr->mModelCalcCS.unlock();
                return bone_name;
            }
            num_bone += j;
        }
    }
    model_mgr->mModelCalcCS.unlock();
    return sead::SafeString::cEmptyString;
}

// NON_MATCHING: codegen only. The original compares the name with sead::SafeString::cEmptyString
// with the two assurance calls of that comparison resolved away, because the empty string constant
// is a plain string whose assurance call does nothing; this code keeps those two calls. The
// comparison and its result are the same. The size is 552 bytes, against 556 in the original.
void ParticleMgr::getBoneMtx(sead::Matrix34f* mtx, const sead::SafeString& name, s32 index) {
    *mtx = sead::Matrix34f::ident;

    ModelMgr* model_mgr = ModelMgr::instance();
    model_mgr->mModelCalcCS.lock();
    for (Model& model : model_mgr->mModelCalcList) {
        if (sead::SafeString::cEmptyString != name)
            continue;

        s32 num_bone = 0;
        for (s32 i = 0; i < model.getUnits().size(); ++i) {
            ModelUnit* unit = model.getUnits()[i]->mModelUnit;
            s32 j = 0;
            for (; j < unit->getBoneNum(); ++j) {
                if (num_bone + j != index)
                    continue;

                unit->getBoneWorldMatrix(mtx, j);
                model_mgr->mModelCalcCS.unlock();
                return;
            }
            num_bone += j;
        }
    }
    model_mgr->mModelCalcCS.unlock();
}

// NON_MATCHING: codegen only. The original compares the name with sead::SafeString::cEmptyString
// with the two assurance calls of that comparison resolved away, because the empty string constant
// is a plain string whose assurance call does nothing; this code keeps those two calls. The
// comparison and its result are the same. The size is 392 bytes, against 384 in the original.
void ParticleMgr::getModelRootMtx(sead::Matrix34f* mtx, const sead::SafeString& name) {
    *mtx = sead::Matrix34f::ident;

    ModelMgr* model_mgr = ModelMgr::instance();
    model_mgr->mModelCalcCS.lock();
    for (Model& model : model_mgr->mModelCalcList) {
        if (sead::SafeString::cEmptyString != name)
            continue;

        *mtx = model.getMatrix();
        break;
    }
    model_mgr->mModelCalcCS.unlock();
}

// NON_MATCHING: codegen only (1032 vs 1040 bytes). The range test that selects the shader type of
// the override is compiled as a single unsigned comparison here instead of a sign test followed by
// a signed comparison. The sign extension of the core index for the per-core render state is
// placed differently in the two shader type branches, so that one branch reloads the extended
// index while the other extends it again. The temporaries of the core time and draw parameter
// computations are assigned to other registers and stack slots. The operations, the order of the
// calls and the control flow are the same.
void ParticleMgr::drawList(agl::DrawContext* draw_context, const s32* groups, s32 count, u32 mask,
                           const ParticleDrawArg* arg, bool param) {
    // The particle draw lists of a skipped frame are not drawn.
    if (mFlags.isAnyOn({Flag::SkipFrame, Flag::SkipDraw}))
        return;

    const u32 core_index = sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];

    // The draw step is measured as the last time kind, which drawCpuLoadMin() shows as the draw
    // load.
    {
        const u32 time_index =
            sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];
        if (!mCoreTimeSuspended[time_index]) {
            mCoreTimeKind[time_index] = cDrawTimeKind;
            mCoreStartTick[time_index] = nn::os::GetSystemTick().GetInt64Value();
        }
    }

    // The particles of the draw list need the shader mode of the pass they are drawn in.
    if (draw_context->mShaderMode != agl::cShaderMode_UniformBlock ||
        draw_context->mForceShaderModeChange != arg->mShaderMode) {
        draw_context->changeShaderMode(agl::cShaderMode_UniformBlock,
                                       static_cast<agl::ShaderOptimizeType>(arg->mShaderMode));
    }

    // The particle system keeps the view a core draws the particles for in its render state.
    {
        const s32 core_id = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());
        if (mPtclSystem->GetCoreCount() > core_id)
            getCoreState(mPtclSystem, core_id)->mViewMask = 1u << arg->mViewIndex;
    }

    // The water compute shader has to fill its buffer before the draw lists are drawn.
    if (arg->mPass == ParticlePass::Water) {
        mCoreTimeSuspended[core_index] = true;
        ParticleCS::prepareWater(draw_context, this, const_cast<ParticleDrawArg*>(arg), groups,
                                 count);
        mCoreTimeSuspended[core_index] = false;
    }

    // The particle system's draw callback reads the shader type of the draw list from the render
    // state of the core; the override only selects a shader type for the draw lists that are
    // drawn with the normal one.
    if (arg->mShaderType == ParticleShaderType::Normal) {
        if (sShaderTypeOverride >= 0 && sShaderTypeOverride <= 2) {
            if (mPtclSystem->GetCoreCount() > static_cast<s32>(core_index))
                getCoreState(mPtclSystem, static_cast<s32>(core_index))->mShaderType =
                    sShaderTypeOverride;
        }
    } else if (arg->mShaderType <= ParticleShaderType::AlphaTest) {
        if (mPtclSystem->GetCoreCount() > static_cast<s32>(core_index)) {
            getCoreState(mPtclSystem, static_cast<s32>(core_index))->mShaderType =
                static_cast<s32>(arg->mShaderType);
        }
    }

    mPtclSystem->beginRender(draw_context->getCommandBuffer(), arg->mProjectionMatrix,
                             arg->mViewMatrix, arg->mCameraPosition, arg->mNear, arg->mFar,
                             arg->mFrustumFovy);

    if (mDrawCallback != nullptr)
        mDrawCallback(mPtclSystem, arg);

    // The particles of the draw list are drawn on the core the game runs on.
    for (s32 i = 0; i < count; ++i)
        mPtclSystem->AddSortBuffer(sead::CoreInfo::getCurrentCoreId(), groups[i], mask);

    // Group 0x3f holds the emitters of the model scene, which the draw list draws as well.
    if (param)
        mPtclSystem->AddSortBuffer(sead::CoreInfo::getCurrentCoreId(), 0x3f, mask);

    // The particle system asks the particle manager to draw the emitters of the draw list.
    mPtclSystem->mDrawEmitterProfilerCallback = &drawEmitter;

    mPtclSystem->DrawSortBuffer(sead::CoreInfo::getCurrentCoreId(),
                                draw_context->getCommandBuffer(), true,
                                const_cast<ParticleDrawArg*>(arg));

    // The shader type of the core is only set while the draw list is drawn.
    {
        if (mPtclSystem->GetCoreCount() > static_cast<s32>(core_index)) {
            getCoreState(mPtclSystem, static_cast<s32>(core_index))->mShaderType =
                static_cast<s32>(ParticleShaderType::Normal);
        }
    }

    if (arg->mPass == ParticlePass::Water)
        ParticleCS::disorganizeWater(this, const_cast<ParticleDrawArg*>(arg));

    // Pass 0xe has no enumerator in ParticlePass yet; it is the other pass of the metaball
    // effect.
    if (arg->mPass == ParticlePass::OpaMask || arg->mPass == static_cast<ParticlePass>(0xe))
        ParticleCS::disorganizeMetaball(this, const_cast<ParticleDrawArg*>(arg));

    // End the measurement of the draw step.
    {
        const u32 time_index =
            sCoreIndexTable[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())];
        if (!mCoreTimeSuspended[time_index]) {
            const u64 tick = nn::os::GetSystemTick().GetInt64Value();
            const s32 kind = mCoreTimeKind[time_index];
            mCoreTimes[kind] += tick - mCoreStartTick[time_index];
            mCoreTimeKind[time_index] = -1;
        }
    }
}

// The percentages are shown relative to one frame at 60 fps.
static constexpr f32 cFrameTimeMs = 1000.0f / 60.0f;

/// Draws how much of a frame's time the particle calculation and the particle draw of the previous
/// frame took.
void ParticleMgr::drawCpuLoadMin(sead::TextWriter* writer) {
    sead::FixedSafeString<256> text;

    // The calculation time is the sum of every time kind before the draw kind.
    u64 calc_ticks = 0;
    for (s32 i = 0; i < cDrawTimeKind; ++i)
        calc_ticks += mPrevCoreTimes[i];

    const sead::TickSpan calc_span(calc_ticks);
    const sead::TickSpan draw_span(mPrevCoreTimes[cDrawTimeKind]);

    text.format("Calc:%5.2f％ Draw:%5.2f％\n",
                static_cast<f32>(calc_span.toMicroSeconds()) / 1000.0f / cFrameTimeMs * 100.0f,
                static_cast<f32>(draw_span.toMicroSeconds()) / 1000.0f / cFrameTimeMs * 100.0f);
    writer->printf(text.cstr());
}

}  // namespace gsys
