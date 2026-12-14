#include "Game/Actor/AI/aiSignalFlowchartRootAI.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtEventSysActors.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Resource/Event/resResourceEventFlow.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/Resource/resTempResourceLoader.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace uking::ai {

// The handle for the shared event flowchart resource, and the resource itself. Both are owned by
// the first SignalFlowchartRootAI that had to load the resource.
ksys::res::Handle* sHandle = nullptr;
ksys::res::EventFlowchart* sResource = nullptr;

// NON_MATCHING: the compiler schedules the independent member initialisation stores in a
// different order than the original; the initialised values are identical.
SignalFlowchartRootAI::SignalFlowchartRootAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mResEventFlowFile = nullptr;
    mFlowchart = nullptr;
}

SignalFlowchartRootAI::~SignalFlowchartRootAI() {
    if (!mIsResourceOwner)
        return;

    if (!sHandle)
        return;

    sHandle->requestUnload2();
    delete sHandle;
    sHandle = nullptr;
}

// NON_MATCHING: the compiler places the loader's local state in a smaller stack frame and
// schedules the independent stores differently; the same calls are made with the same arguments.
void SignalFlowchartRootAI::loadResource(sead::Heap* heap) {
    ksys::res::TempResourceLoader::LoadArg arg;
    arg.retry_on_failure = true;
    arg.use_handle = true;
    arg.load_req.mRequester = "SignalFlowchartRootAI";
    arg.load_req.mPath = "Event/SignalFlowchart.beventpack";
    arg.load_req.mReserveRefCount = false;
    arg.load_req.mLoadDataAlignment = 0x100;

    ksys::res::TempResourceLoader loader;
    {
        ksys::res::TempResourceLoader::InitArg init_arg{};
        ksys::res::ResourceMgrTask::instance()->initTempResourceLoader(&loader, init_arg);
    }
    loader.load(arg);

    ksys::res::LoadRequest request;
    request.mRequester = "SignalFlowchartRootAI";
    request.mPackHandle = &loader.getHandle();
    request.mIsOnDemandLoad = true;

    auto* handle = new (heap) ksys::res::Handle();
    sHandle = handle;
    auto* resource = handle->load("EventFlow/SignalFlowchart.bfevfl", &request);
    sResource = sead::DynamicCast<ksys::res::EventFlowchart>(resource);
}

// NON_MATCHING: the compiler strength-reduces the object/binding loops into pointer arithmetic
// and schedules the builder setup differently; the logic is identical.
bool SignalFlowchartRootAI::init_(sead::Heap* heap) {
    if (!sResource) {
        loadResource(ksys::util::getDebugHeap());
        mIsResourceOwner = true;
    }

    mResEventFlowFile = sResource->getRes();
    mFlowchart = mResEventFlowFile->flowcharts.Get()->Get();

    const evfl::ResFlowchart* flowchart = mFlowchart;
    evfl::FlowchartContext::Builder builder({&flowchart, 1});
    if (!builder.SetEntryPoint("SignalFlowchart",
                               mIsResourceOwner ? "PlayerOnGround" : mEventFlowEntryName_m.cstr()))
        return false;

    if (!builder.Build(&mFlowchartContext, ksys::evt::makeEvflAllocateArg(heap)))
        return false;

    auto& objs = mFlowchartContext.GetObjs();
    for (auto& obj : objs) {
        for (auto& binding : obj.GetActBinder().GetBindings()) {
            if (binding.IsUsed() && !binding.IsInitialized()) {
                binding.SetUserData(nullptr);
                binding.SetInitialized(true);
            }
        }
    }

    for (auto& obj : objs) {
        bindActions(obj.GetActBinder(), *this);
        bindQueries(obj.GetActBinder(), *this);
    }

    return true;
}

void SignalFlowchartRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    mStarted = false;
    _3b9 = false;
    mSignalType = 0;
}

void SignalFlowchartRootAI::leave_() {
    mDoneHandler.~ActionDoneHandler();
    mDoneHandler.Reset();
    mFlowchartContext.Clear();
}

void SignalFlowchartRootAI::calc_() {
    if (mActor->checkBasicSig()) {
        if (!mStarted) {
            mFlowchartContext.Start(nullptr);
            mStarted = true;
        } else if (mDoneHandler.IsFlowchart()) {
            if (mDoneHandler.GetFlowchartContext() && mDoneHandler.GetNodeIdx() >= 0 &&
                mDoneHandler.GetFlowchartObj() && !mDoneHandler.IsHandled()) {
                mDoneHandler.MarkHandled();
                mDoneHandler.InvokeFromFlowchartImpl();
            }
        } else {
            if (mDoneHandler.GetFlowchartObj() && !mDoneHandler.IsHandled()) {
                mDoneHandler.MarkHandled();
                mDoneHandler.InvokeFromTimelineImpl();
            }
        }
    } else if (mSignalType == 0) {
        mActor->emitBasicSigOff();
    }

    if (mFlowchartContext.GetNumAllocatedNodes() == 0)
        setFinished();
}

void SignalFlowchartRootAI::loadParams_() {
    getMapUnitParam(&mEventFlowName_m, "EventFlowName");
    getMapUnitParam(&mEventFlowEntryName_m, "EventFlowEntryName");
}

// NON_MATCHING: the compiler schedules the source-reset stores of the inlined move constructor
// differently; the moved handler is the same.
void SignalFlowchartRootAI::onEventAction(const evfl::ActionArg& arg,
                                          evfl::ActionDoneHandler done) {
    auto* handler = static_cast<ActionEntry*>(arg.action_user_data);
    handler->mAI->handleEventAction(arg, std::move(done));
}

// NON_MATCHING: the compiler keeps the two parameter-name views in distinct stack slots instead
// of reusing one, so the frame is larger; the logic is identical.
void SignalFlowchartRootAI::handleEventAction(const evfl::ActionArg& arg,
                                              evfl::ActionDoneHandler done) {
    auto* handler = static_cast<ActionEntry*>(arg.action_user_data);
    const char* name = handler->mResAction->name.Get()->data();

    if (sead::SafeString(name) == "Demo_SendSignal") {
        s32 signal_type;
        if (arg.param_accessor.FindInt(&signal_type, "SignalType")) {
            s32 value;
            if (arg.param_accessor.FindInt(&value, "Value")) {
                mSignalType = signal_type;
                if (signal_type == 0) {
                    if (value != 0)
                        mActor->emitBasicSigOn();
                    else
                        mActor->emitBasicSigOff();
                }
            }
        }

        if (done.IsFlowchart()) {
            if (done.GetFlowchartContext() && done.GetNodeIdx() >= 0 && done.GetFlowchartObj() &&
                !done.IsHandled()) {
                done.MarkHandled();
                done.InvokeFromFlowchartImpl();
            }
        } else {
            if (done.GetFlowchartObj() && !done.IsHandled()) {
                done.MarkHandled();
                done.InvokeFromTimelineImpl();
            }
        }
    } else if (sead::SafeString(name) == "Demo_LoopEnd") {
        mDoneHandler = std::move(done);
    } else {
        if (done.IsFlowchart()) {
            if (done.GetFlowchartContext() && done.GetNodeIdx() >= 0 && done.GetFlowchartObj() &&
                !done.IsHandled()) {
                done.MarkHandled();
                done.InvokeFromFlowchartImpl();
            }
        } else {
            if (done.GetFlowchartObj() && !done.IsHandled()) {
                done.MarkHandled();
                done.InvokeFromTimelineImpl();
            }
        }
    }
}

s32 SignalFlowchartRootAI::onEventQuery(const evfl::QueryArg& arg) {
    auto* handler = static_cast<QueryEntry*>(arg.query_user_data);
    auto* actor = ksys::evt::Manager::instance()->getEventSysActors()->getActor();
    if (!actor)
        return 0;

    auto* query = actor->getRootAi()->getQueries().getQuery(handler->mResQuery->name.Get()->data());
    if (!query)
        return 0;

    query->loadParams(arg);
    return query->doQuery();
}

// NON_MATCHING: the compiler schedules the stores of the registered handler entry and orders the
// loop index computations differently; the registered values are identical.
long SignalFlowchartRootAI::bindActions(evfl::ActBinder& binder, SignalFlowchartRootAI& self) {
    u8 ok = 0;
    u8 failed = 0;

    auto& bindings = binder.GetBindings();
    for (auto binding = bindings.begin(); binding != bindings.end(); ++binding) {
        if (!binding->IsUsed() || !binding->IsInitialized())
            continue;

        auto& actions = binding->GetActions();
        for (auto action = actions.begin(); action != actions.end(); ++action) {
            self.mActionHandlers[self.mNumActionHandlers].mAI = &self;
            self.mActionHandlers[self.mNumActionHandlers].mResAction = action->res_action;
            action->handler = onEventAction;
            action->user_data = &self.mActionHandlers[self.mNumActionHandlers];
            ++self.mNumActionHandlers;
            (action->handler ? ok : failed) = true;
        }
    }

    return (int(failed) << 8) | int(ok);
}

// NON_MATCHING: the compiler schedules the stores of the registered handler entry and orders the
// loop index computations differently; the registered values are identical.
long SignalFlowchartRootAI::bindQueries(evfl::ActBinder& binder, SignalFlowchartRootAI& self) {
    u8 ok = 0;
    u8 failed = 0;

    auto& bindings = binder.GetBindings();
    for (auto binding = bindings.begin(); binding != bindings.end(); ++binding) {
        if (!binding->IsUsed() || !binding->IsInitialized())
            continue;

        auto& queries = binding->GetQueries();
        for (auto query = queries.begin(); query != queries.end(); ++query) {
            self.mQueryHandlers[self.mNumQueryHandlers].mAI = &self;
            self.mQueryHandlers[self.mNumQueryHandlers].mResQuery = query->res_query;
            query->handler = onEventQuery;
            query->user_data = &self.mQueryHandlers[self.mNumQueryHandlers];
            ++self.mNumQueryHandlers;
            (query->handler ? ok : failed) = true;
        }
    }

    return (int(failed) << 8) | int(ok);
}

}  // namespace uking::ai
