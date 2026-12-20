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
#include <prim/seadRuntimeTypeInfo.h>
#include <utility/aglDevTools.h>

#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Graphics/gfxSystemTaskParameter.h"

namespace ksys::gfx {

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

}  // namespace ksys::gfx
