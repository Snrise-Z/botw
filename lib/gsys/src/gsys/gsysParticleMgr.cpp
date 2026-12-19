#include "gsys/gsysParticleMgr.h"

#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/os.h>
#include <nn/vfx/vfx_System.h>
#include <nvn/nvn.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <prim/seadTypedBitFlag.h>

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

ParticleMgr::~ParticleMgr() {}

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
    const ParticleSystemLayout* layout = reinterpret_cast<const ParticleSystemLayout*>(mPtclSystem);

    for (s32 i = 0; i < count; ++i) {
        const s32 group = groups[i];
        for (s32 core = 0; core < layout->mCoreStates.size(); ++core) {
            const ParticleSystemCoreState* state = layout->mCoreStates.unsafeGet(core);
            if ((state->mGroupPassMask[group] & mask) != 0)
                return true;
        }
    }

    // Group 0x3f holds the emitters of the model scene, which every pass draws.
    for (s32 core = 0; core < layout->mCoreStates.size(); ++core) {
        const ParticleSystemCoreState* state = layout->mCoreStates.unsafeGet(core);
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

}  // namespace gsys
