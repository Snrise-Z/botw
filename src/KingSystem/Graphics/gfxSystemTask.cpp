#include "KingSystem/Graphics/gfxSystemTask.h"

#include <controller/seadControllerMgr.h>
#include <framework/seadFramework.h>
#include <framework/seadHeapPolicies.h>
#include <framework/seadTaskBase.h>
#include <framework/seadTaskID.h>
#include <framework/seadTaskMgr.h>
#include <gsys/gsysModelViewInfo.h>
#include <gsys/gsysSystemTask.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <ptcl/seadPtclConfig.h>
#include <utility/aglDevTools.h>

#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Graphics/gfxSystemTaskParameter.h"

namespace ksys::gfx {

SystemTaskParam::SystemTaskParam()
    : mParent(nullptr), mHeap(nullptr), mDebugHeap(nullptr), mSystemResource(nullptr),
      mResource(nullptr), mAppResource(nullptr), mFrameWorkerMgr(nullptr), mEnableDebugHeap(false) {
}

// NON_MATCHING: the two CreateArg locals are assigned to different stack slots, and the heap-policy
// initialisation loops use a different peel/unroll and branch form; the instructions and behaviour
// are otherwise the same.
void createGsysSystemTask(const SystemTaskParam& param, sead::Framework* framework) {
    auto* parameter = new (param.mHeap)
        SystemTaskParameter(param.mHeap, param.mDebugHeap, param.mEnableDebugHeap);

    sead::TaskBase::CreateArg arg;
    arg.factory = sead::TaskClassID(&SystemTask_factory);
    arg.parent = param.mParent;
    arg.parameter = parameter;

    arg.heap_policies.mPolicies[arg.heap_policies.mPrimaryIndex].parent = param.mHeap;
    for (s32 i = 0; i < sead::HeapMgr::getRootHeapNum(); ++i)
        arg.heap_policies.mPolicies[i].adjust = 1;

    sead::TaskBase::CreateArg create_arg = arg;
    create_arg.instance_cb =
        reinterpret_cast<sead::TaskBase::CreateArg::SingletonFunc>(&gsys::SystemTask::setInstance);
    sead::TaskBase* task = framework->mTaskMgr->createTaskSync(create_arg);
    sead::DynamicCast<gsys::SystemTask>(task);

    gsys::SystemTask* system_task = gsys::SystemTask::instance();
    agl::utl::DevTools::setMeterScale(1.0f);
    system_task->createResource(param.mResource, param.mSystemResource, param.mAppResource,
                                parameter->mHeap);

    system_task->setFrameWorkerMgr(param.mFrameWorkerMgr);
    // Switch the GPU update over to the framework's wait-draw-done callback: the mask 0xff37fffd
    // clears the wait-draw-done flag together with the worker-manager update flag and bits 22/23,
    // and the wait-draw-done flag is then set again.
    system_task->mFlags &=
        ~(gsys::SystemTask::Flag_WaitDrawDoneCallback |
          gsys::SystemTask::Flag_UseWorkerMgrForUpdateGPU | (1u << 22) | (1u << 23));
    system_task->mFlags |= gsys::SystemTask::Flag_WaitDrawDoneCallback;
    system_task->setController(sead::ControllerMgr::instance()->getController(0));
    gsys::ModelViewInfo::enableLodCalcSimple(true);

    agl::lyr::Renderer* renderer = agl::lyr::Renderer::instance();
    if (!renderer->isDrcEnabled())
        renderer->mFlags |= 0x18;
    renderer->getRenderDisplay(0)->setClearFlag(0);
    renderer->getRenderDisplay(1)->setClearFlag(0);
    renderer->mJobIndexSecondQueueMax = 10;
    renderer->mJobIndexThirdQueueMax = 9;
    renderer->mDebugCameraToggleFlag = 3;
}

/// The particle configuration the gsys system task is created with.
sead::ptcl::Config sVfxConfig;

// NON_MATCHING: the guarded size static sits at a different offset in this unit's .bss than in the
// original, so the address arithmetic differs slightly; the value and behaviour are the same.
sead::Vector2i& getFrameBufferSize() {
    static sead::Vector2i size(0x780, 0x438);
    return size;
}

// NON_MATCHING: the guarded size static sits at a different offset in this unit's .bss than in the
// original, so the address arithmetic differs slightly; the value and behaviour are the same.
sead::Vector2i& getDisplaySize() {
    static sead::Vector2i size(0x500, 0x2d0);
    return size;
}

// NON_MATCHING: the two guarded size statics sit at different offsets in this unit's .bss (so the
// address arithmetic around them differs), the independent CreateArg and particle-config stores are
// scheduled in a different order, and the DRC frame buffer size is written as two separate words
// instead of one. The calls, stored values and behaviour are the same.
sead::TaskBase* SystemTask_factory(const sead::TaskConstructArg& arg) {
    auto* parameter = static_cast<SystemTaskParameter*>(arg.param);
    sead::Heap* const heap = arg.heap_array->mHeaps[0];

    gsys::SystemTask::CreateArg create_arg;
    create_arg.mHeap = heap;
    create_arg.mDebugHeap = parameter->mDebugHeap;

    create_arg.mFrameBufferSize[0] = getFrameBufferSize();
    create_arg.mDisplaySize[0] = getDisplaySize();
    create_arg.mFrameBufferSize[1] = sead::Vector2i(0x356, 0x1e0);
    create_arg.mDisplaySize[1] = getDisplaySize();

    create_arg.mWorkHeapSize = 0xa00000;
    create_arg.mDynamicTextureAllocSize = 0x7800000;
    create_arg.mDynamicTextureHeapSize = 0x3c00000;
    create_arg.mModelHeapSize = 0x400000;
    create_arg.mMinBlockSize = 0x4000;
    create_arg.mEnableGammaCorrect = true;
    create_arg.mCreateScreenShotSystem = parameter->mDebugHeap != nullptr;
    create_arg.mEnableDebugHeap = parameter->mEnableDebugHeap;
    create_arg.mParticleWork = &sVfxConfig;
    create_arg.mEnableParticleLinearDepth = true;
    create_arg.mGpuParticleHeapSize = 0x500000;
    create_arg.mEffectModelHeapSize = 0x24cccc;
    create_arg.mFileIOCheckout = true;
    create_arg.mModelWorkBufferSize = 0x60000;

    sVfxConfig.mEmitterCount = 0x400;
    sVfxConfig.mEmitterSetCount = 0x100;
    sVfxConfig.mStripeSystemCount = 0x100;
    sVfxConfig.mSuperStripeSystemCount = 0x40;
    sVfxConfig.mResourceCount = 0x100;
    sVfxConfig.mTempBufferWorkSize = 0xc0000;
    sVfxConfig.mEmitterGroupCount = 0x100;

    return new (heap) gsys::SystemTask(create_arg, arg);
}

}  // namespace ksys::gfx
