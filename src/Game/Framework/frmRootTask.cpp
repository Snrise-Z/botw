#include "Game/Framework/frmRootTask.h"

#include <framework/seadGameFramework.h>
#include <framework/seadMethodTreeMgr.h>
#include <framework/seadTaskMgr.h>
#include <gfx/seadCamera.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeapMgr.h>
#include <thread/seadCriticalSection.h>

#include "Game/Actor/actActorFactory.h"
#include "Game/Actor/actCameraActorHolder.h"
#include "Game/Actor/actRoot7.h"
#include "Game/Actor/aiActionFactories.h"
#include "Game/Actor/aiAiFactories.h"
#include "Game/Actor/aiQueryFactories.h"
#include "Game/Event/EventMgr.h"
#include "Game/Framework/frmCaptureGate.h"
#include "Game/Framework/frmErrorViewerTask.h"
#include "Game/Framework/frmLayerFactory.h"
#include "Game/Framework/frmSystem.h"
#include "Game/GameConfig.h"
#include "Game/InputReplayRecorderMgrMaybe.h"
#include "Game/PauseCtrl.h"
#include "Game/Root2.h"
#include "Game/Save/SaveSystem.h"
#include "Game/Scene/SceneMgr.h"
#include "Game/UI/uiScreenFactory.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Camera/ProjLookAtCamera.h"
#include "KingSystem/Framework/frmMCMgr.h"
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Graphics/gsysSystemTask.h"
#include "KingSystem/System/BasicProfiler.h"
#include "KingSystem/System/ControllerEnableMgr.h"
#include "KingSystem/System/ControllerEnableRequester.h"
#include "KingSystem/System/DebugBoardMgr.h"
#include "KingSystem/System/MaskController.h"
#include "KingSystem/System/Rumble.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Volante/vltLayerMgrTask.h"
#include "KingSystem/ksys.h"

namespace uking {

void initMapStaticResources(sead::Heap* heap);
void initBehaviorFactories();

void changeSceneImpl(void* arg0, void* arg1, s32 arg2, s32 arg3);
void (*sChangeSceneImpl)(void*, void*, s32, s32);

namespace act {
bool checkActorHasTagCanGetPouchCb(void* actor);
}  // namespace act

}  // namespace uking

namespace nn::diag {

/// LIBRARY GAP (nnsdk): the nnsdk headers do not declare this function yet.
bool IsDebuggerAttached();

}  // namespace nn::diag

namespace ksys {

// Whether the game is running without a debug heap (i.e. in a retail build).
bool sNoDebugHeap;

// Cached from the game configuration in RootTask::prepare.
bool sTerrainLoadingDisabled;

}  // namespace ksys

namespace uking::frm {

namespace {

/// Fills the heap policies of `arg` with `heap` for every root heap.
void setHeapPolicies(sead::TaskBase::CreateArg& arg, sead::Heap* heap) {
    for (s32 i = 0; i < sead::HeapMgr::getRootHeapNum(); ++i)
        arg.heap_policies.mPolicies[i].parent = heap;
}

}  // namespace

RootTask::~RootTask() = default;

void RootTask::onInfLoop(const sead::InfLoopChecker::InfLoopParam&) {
    sead::system::Print("----- inf loop detected -----\n");
    sead::system::Halt();
}

// NON_MATCHING: sead defines TaskBase::getFramework() out of line, so it is called instead of the
// original's inlined load; sead's DelegateEvent::Slot has no assignment operator for a delegate, so
// the slot is rebuilt in place, which also runs the destructor's (no-op) release check; the HostIO
// heap-size stores are also scheduled in a different order. There is no behavioural difference.
void RootTask::prepare() {
    if (ksys::util::getDebugHeap() == nullptr)
        ksys::sNoDebugHeap = true;

    ksys::BasicProfiler::push("RootTask::prepare");

    mHostioParameter.heapSize = 0x400000;
    mHostioParameter.heapSize2 = 0x100000;
    mHostioParameter.heapSize3 = 0x100000;
    mHostioParameter.flags &= ~0x11;

    sead::Framework::CreateSystemTaskArg arg;
    arg.hostio_parameter = reinterpret_cast<sead::HostIOMgr::Parameter*>(&mHostioParameter);
    arg.infloop_unk = 0x40000;
    arg.heap = ksys::util::getDebugHeap();
    if (!nn::diag::IsDebuggerAttached())
        arg.infloop_detection_span = sead::TickSpan::makeFromSeconds(30);

    getFramework()->createSystemTasks(this, arg);

    ksys::sTerrainLoadingDisabled = uking::GameConfig::instance()->isTerrainLoadingDisabled();

    // sead::DelegateEvent::Slot cannot install a delegate after construction, so rebuild the slot
    // in place instead of assigning a temporary Slot (which would copy the whole slot).
    using InfLoopSlot = sead::InfLoopChecker::InfLoopEvent::Slot;
    mInfLoopEventSlot.~InfLoopSlot();
    new (&mInfLoopEventSlot)
        InfLoopSlot(sead::Delegate1<RootTask, const sead::InfLoopChecker::InfLoopParam&>(
            this, &RootTask::onInfLoop));
    if (auto* checker = sead::InfLoopChecker::instance())
        checker->getEvent().connect(mInfLoopEventSlot);

    ksys::BasicProfiler::pop("RootTask::prepare");
}

// NON_MATCHING: sead does not model the delegate-based sead::TreeMap::erase(map, key, delegate, 0)
// overload the original calls, so ksys::vlt::NodeMap<T>::eraseEntry stands in for it and the
// callback sead::TreeMap::eraseNodeForClear__1 (0x71007c8c10) is modelled as
// ksys::vlt::NodeMap<T>::destroyValue. The value is still destroyed and recycled into the value
// free list before the node is dropped, and a missing key still bails out; only the call target
// and a few surrounding instructions differ.
void RootTask::exit() {
    ksys::vlt::CameraMgrTask::instance()->mNodeMap.erase("DefaultCamera");
    ksys::vlt::CameraMgrTask::deleteInstance();
    ksys::vlt::LayerMgrTask::deleteInstance();
    Root2::deleteInstance();
    ksys::Rumble::instance()->stopVibration();
    ksys::Rumble::deleteInstance();
    ControllerEnableRequester::deleteInstance();

    if (mSeadController) {
        delete mSeadController;
        mSeadController = nullptr;
    }

    uking::act::CameraActorHolder::deleteInstance();
    uking::act::Root7::deleteInstance();
    ksys::deleteInstanceForNFPAwarenessAndKingEditor();
}

void RootTask::enter() {}

// NON_MATCHING: the compiler assigns the task creation argument and its copy to swapped stack
// slots (and therefore registers), which cascades into a different register allocation and
// instruction order throughout the function. The behaviour is identical.
void RootTask::calc() {
    switch (static_cast<State>(mState)) {
    case State::Init: {
        ksys::BasicProfiler::push("RootTask::calc");

        mErrorViewerHeap = sead::ExpHeap::create(0xa00, "Error Viewer", mHeapArray.getPrimaryHeap(),
                                                 8, sead::Heap::cHeapDirection_Forward, false);
        mVolanteHeap = sead::ExpHeap::create(0x4000, "Volante", mHeapArray.getPrimaryHeap(), 8,
                                             sead::Heap::cHeapDirection_Forward, false);

        CaptureGate::createInstance(mHeapArray.getPrimaryHeap());
        CaptureGate::instance()->init();

        {
            sead::TaskBase::CreateArg arg(sead::TaskClassID("ErrorViewerTask"));
            arg.parent = this;
            arg.factory = sead::TaskClassID(&sead::TTaskFactory<ErrorViewerTask>);
            arg.parameter = nullptr;
            setHeapPolicies(arg, mErrorViewerHeap);

            sead::TaskMgr* task_mgr = reinterpret_cast<sead::Framework*>(getFramework())->mTaskMgr;
            sead::TaskBase::CreateArg arg_ = arg;
            arg_.instance_cb = reinterpret_cast<sead::TaskBase::CreateArg::SingletonFunc>(
                &ErrorViewerTask::setInstance);
            sead::TaskBase* task = task_mgr->createTaskSync(arg_);
            sead::DynamicCast<ErrorViewerTask>(task);
        }

        mKingSystemHeap = sead::ExpHeap::create(0, "KingSystem", mHeapArray.getPrimaryHeap(), 8,
                                                sead::Heap::cHeapDirection_Forward, false);
        mSoundCalcThread = new (mVolanteHeap) SoundCalcThread(mKingSystemHeap, mVolanteHeap);
        mSoundCalcThread->start();

        mState = static_cast<u8>(State::WaitForSoundThread);
        ksys::BasicProfiler::pop("RootTask::calc");
        break;
    }

    case State::WaitForSoundThread: {
        if (mSoundCalcThread->isDone()) {
            mSoundCalcThread->quitAndDestroySingleThread(false);
            delete mSoundCalcThread;
            mSoundCalcThread = nullptr;
            mState = static_cast<u8>(State::PreInitialize);
        }
        break;
    }

    case State::PreInitialize: {
        mRootTaskParam.heap_size = ksys::sNoDebugHeap ? 0 : 0x3c00000;
        mRootTaskParam.app_name = "U-King";

        sead::ScopedCurrentHeapSetter setter(mKingSystemHeap);
        ksys::InitParams params;
        params.king_sys_heap = mKingSystemHeap;
        params.debug_heap = ksys::util::getDebugHeap();
        params.framework = reinterpret_cast<sead::Framework*>(getFramework());
        params.root_task = this;
        params.root_task_param = &mRootTaskParam;
        params.screen_factory = new (mKingSystemHeap) ui::ScreenFactory();
        params.screen_factory_flags = 1;
        params.app_def_path = "AIDef_Game.product.byml";
        params.system_pause_mgr = &mSystemPauseMgr;
        params.resource_heap_flags = 0;
        ksys::preInitializeApp(params);

        mState = static_cast<u8>(State::WaitForPreInitialize);
        break;
    }

    case State::WaitForPreInitialize: {
        if (!ksys::checkPreInitializeResourcesStillLoading())
            mState = static_cast<u8>(State::Initialize);
        break;
    }

    case State::Initialize: {
        sead::ScopedCurrentHeapSetter setter(mKingSystemHeap);
        ksys::InitParams params;
        params.king_sys_heap = mKingSystemHeap;
        params.debug_heap = ksys::util::getDebugHeap();
        params.framework = reinterpret_cast<sead::Framework*>(getFramework());
        params.root_task = this;
        params.root_task_param = &mRootTaskParam;
        params.screen_factory = new (mKingSystemHeap) ui::ScreenFactory();
        params.screen_factory_flags = 1;
        params.app_def_path = "AIDef_Game.product.byml";
        params.system_pause_mgr = &mSystemPauseMgr;
        params.resource_heap_flags = 0;
        ksys::InitializeApp(params);

        mKingSystemHeap->adjust();

        if (ksys::act::Attention::instance())
            ksys::act::Attention::instance()->setSomeFn(&uking::act::checkActorHasTagCanGetPouchCb);

        mState = static_cast<u8>(State::PostInitialize);
        break;
    }

    case State::PostInitialize: {
        mState = static_cast<u8>(State::PreSetup);
        break;
    }

    case State::PreSetup: {
        mState = static_cast<u8>(State::Setup);
        break;
    }

    case State::Setup: {
        ksys::Rumble::createInstance(mHeapArray.getPrimaryHeap());
        ksys::Rumble::instance()->init(mHeapArray.getPrimaryHeap());
        ControllerEnableRequester::createInstance(mHeapArray.getPrimaryHeap());
        uking::sChangeSceneImpl = &uking::changeSceneImpl;
        uking::initMapStaticResources(mHeapArray.getPrimaryHeap());

        {
            sead::TaskBase::CreateArg arg(sead::TaskClassID("LayerMgrTask"));
            arg.parent = this;
            setHeapPolicies(arg, mVolanteHeap);

            sead::TaskBase::CreateArg arg_ = arg;
            arg_.instance_cb = ksys::vlt::LayerMgrTask::setInstance;
            sead::TaskBase* task = mTaskMgr->createTaskSync(arg_);
            sead::DynamicCast<ksys::vlt::LayerMgrTask>(task);
        }

        Root2::createInstance(mHeapArray.getPrimaryHeap());
        PauseCtrl::createInstance(mHeapArray.getPrimaryHeap());
        DebugBoardMgr::createInstance(mHeapArray.getPrimaryHeap());

        {
            auto* framework = reinterpret_cast<sead::Framework*>(getFramework());
            DebugBoardMgr::InitArg arg;
            arg.heap = mHeapArray.getPrimaryHeap();
            arg.framework = sead::DynamicCast<sead::GameFramework>(framework);
            DebugBoardMgr::instance()->init(arg);
        }

        ControllerEnableMgr::createInstance(mHeapArray.getPrimaryHeap());
        ControllerEnableMgr::instance()->init(mHeapArray.getPrimaryHeap());
        InputReplayRecorderMgrMaybe::createInstance(mHeapArray.getPrimaryHeap());
        InputReplayRecorderMgrMaybe::instance()->initStubbed(mHeapArray.getPrimaryHeap());
        MaskController::createInstance(mHeapArray.getPrimaryHeap());
        MaskController::instance()->init(mHeapArray.getPrimaryHeap());
        ksys::act::Attention::instance()->setController(
            MaskController::instance()->getController(1));

        mSeadController = new (mHeapArray.getPrimaryHeap()) ksys::frm::SeadController(0);
        ksys::frm::SeadController::setInstance(mSeadController);

        {
            sead::TaskBase::CreateArg arg(sead::TaskClassID("CameraMgrTask"));
            arg.parent = this;
            arg.parameter = &mCameraMgrTaskParam;
            setHeapPolicies(arg, mVolanteHeap);
            mCameraMgrTaskParam.mCameraCount = 3;

            sead::TaskBase::CreateArg arg_ = arg;
            arg_.instance_cb = ksys::vlt::CameraMgrTask::setInstance_;
            sead::TaskBase* task = mTaskMgr->createTaskSync(arg_);
            sead::DynamicCast<ksys::vlt::CameraMgrTask>(task);
        }

        auto* camera = cam::createDefaultCamera(&ksys::vlt::CameraMgrTask::instance()->mNodeMap,
                                                "DefaultCamera", mHeapArray.getPrimaryHeap());
        if (camera) {
            camera->setNear(0.01f);
            cam::updateMatrix(camera);
        }

        if (auto* layer_mgr_task = ksys::vlt::LayerMgrTask::instance()) {
            sead::ScopedCurrentHeapSetter setter(mHeapArray.getPrimaryHeap());
            auto* layer_mgr = &layer_mgr_task->mNodeMap;
            LayerFactory::makeLayer3D(layer_mgr, 1, "TV_0", false, nullptr);
            LayerFactory::makeLayer3D(layer_mgr, 10, "TV_0_OnUI", false, nullptr);
            LayerFactory::makeLayer3DForUI(layer_mgr, 8, "ForMainUI", false, nullptr);
            LayerFactory::makeLayer3DForUI(layer_mgr, 9, "ForSubUI", true, nullptr);
            LayerFactory::makeLayer3DForUI(layer_mgr, 0xc, "ForMainUITop", false, nullptr);
            LayerFactory::makeLayer3DForUI(layer_mgr, 0xd, "ForSubUITop", true, nullptr);
            LayerFactory::makeLayer2D(layer_mgr, 0x14, "ErrorViewerMain", false, nullptr);
            LayerFactory::makeLayer2D(layer_mgr, 0x15, "ErrorViewerSub", true, nullptr);
            LayerFactory::makeLayer2DForDebug(layer_mgr, 0x16, "ForDebug2DMain", false, nullptr);
            LayerFactory::makeLayer2DForDebug(layer_mgr, 0x17, "ForDebug2DSub", true, nullptr);
            LayerFactory::makeLayer2D(layer_mgr, 0x18, "ForTool2DMain", false, nullptr);
            LayerFactory::makeLayer2D(layer_mgr, 0x19, "ForTool2DSub", true, nullptr);
        }

        {
            auto* camera_mgr = ksys::CameraMgr::instance();
            camera_mgr->__auto0(0, static_cast<sead::LookAtCamera*>(camera));
            camera_mgr->__auto1(0, static_cast<sead::LookAtCamera*>(camera));
            camera_mgr->__auto2(0);
            camera_mgr->__auto3(0);
        }

        uking::act::CameraActorHolder::createInstance(mHeapArray.getPrimaryHeap());
        uking::act::Root7::createInstance(mHeapArray.getPrimaryHeap());
        uking::act::ActorFactoryHolder::createInstance(mHeapArray.getPrimaryHeap());
        uking::act::ActorFactoryHolder::instance()->init(mHeapArray.getPrimaryHeap());
        initActionFactories();
        initAiFactories();
        initBehaviorFactories();
        initQueryFactories();

        SaveSystem::createInstance(mHeapArray.getPrimaryHeap());
        SaveSystem::instance()->init();
        event::EventMgr::createInstance(mHeapArray.getPrimaryHeap());
        event::EventMgr::instance()->init(mHeapArray.getPrimaryHeap());
        SceneMgr::createInstance(mHeapArray.getPrimaryHeap());

        {
            System::InitArg arg;
            arg.heap = mHeapArray.getPrimaryHeap();
            arg.framework = reinterpret_cast<sead::Framework*>(getFramework());
            mSystem = new (mHeapArray.getPrimaryHeap()) System();
            if (!mSystem->init(arg))
                break;
        }

        {
            getMethodTreeMgr()->attachMethod(5, &DebugBoardMgr::instance()->mMethodTreeNode);
            getMethodTreeMgr()->attachMethod(5, &gsys::SystemTask::instance()->mMethodTreeNodes[0]);
            getMethodTreeMgr()->attachMethod(8, &gsys::SystemTask::instance()->mMethodTreeNodes[1]);
            if (auto* gdt_manager = ksys::gdt::Manager::instance()) {
                gdt_manager->mMethodTreeNode.method_tree_mgr->mCS.lock();
                gdt_manager->mMethodTreeNode.method_tree_mgr->attachMethod(
                    8, &gdt_manager->mMethodTreeNode.node);
                gdt_manager->mMethodTreeNode.method_tree_mgr->mCS.unlock();
            }
        }

        if (auto* game_framework = sead::DynamicCast<sead::GameFramework>(
                reinterpret_cast<sead::Framework*>(getFramework())))
            game_framework->setProcessPriority(sead::Framework::cProcessPriority_Normal);

        mHeapArray.getPrimaryHeap()->adjust();

        mState = static_cast<u8>(State::WaitForSystemReady);
        ksys::BasicProfiler::pop("RootTask");
        break;
    }

    case State::WaitForSystemReady: {
        if (mSystem->isReady()) {
            mSystem->finalizeBootup();
            mState = static_cast<u8>(State::Run);
            ksys::frm::MCMgr::instance()->mFlags |= 0x10;
        }
        break;
    }

    case State::Run: {
        sead::Framework* framework = reinterpret_cast<sead::Framework*>(getFramework());
        mSystem->preCalc(framework);
        mSystem->calcAndRunStateMachine(framework);
        mSystem->postCalc(framework);
        break;
    }
    }
}

}  // namespace uking::frm
