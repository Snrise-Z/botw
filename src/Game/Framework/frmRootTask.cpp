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
#include "Game/InputReplayRecorderMgrMaybe.h"
#include "Game/PauseCtrl.h"
#include "Game/Root2.h"
#include "Game/Save/SaveSystem.h"
#include "Game/Scene/SceneMgr.h"
#include "Game/UI/uiScreenFactory.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Framework/frmMCMgr.h"
#include "KingSystem/Framework/frmSeadController.h"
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

// Singletons that own the method tree nodes and the layers created by the root task. Their names
// are unknown; only their addresses are relevant.
extern void* sLayerMethodTreeOwner;  // 0x71025fda58
extern void* sUIMethodTreeOwner;     // 0x7102601c28
extern void* sCameraMapOwner;        // 0x71026522d8
extern void* sLayerMgrOwner;         // 0x7102652458

}  // namespace uking

namespace cam {

void updateMatrix(void* camera);
void* createDefaultCamera(void* camera_map, const sead::SafeString& name, sead::Heap* heap);

}  // namespace cam

namespace ksys {

// Whether the game is running without a debug heap (i.e. in a retail build).
bool sNoDebugHeap;

}  // namespace ksys

// sead::TaskBase::getMethodTreeMgr() is missing from the sead headers in this repository. It is
// declared here with its mangled name so the root task can call it.
extern "C" sead::MethodTreeMgr* _ZNK4sead8TaskBase16getMethodTreeMgrEv(const sead::TaskBase* self);

namespace uking::frm {

namespace {

/// Returns a method tree node that lives `offset` bytes into `owner`.
sead::MethodTreeNode* nodeAt(void* owner, uintptr_t offset) {
    return reinterpret_cast<sead::MethodTreeNode*>(reinterpret_cast<uintptr_t>(owner) + offset);
}

/// Fills the heap policies of `arg` with `heap` for every root heap.
void setHeapPolicies(sead::TaskBase::CreateArg& arg, sead::Heap* heap) {
    for (s32 i = 0; i < sead::HeapMgr::getRootHeapNum(); ++i)
        arg.heap_policies.mPolicies[i].parent = heap;
}

}  // namespace

RootTask::~RootTask() = default;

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
        params._30 = 1;
        params.app_def_path = "AIDef_Game.product.byml";
        params.system_pause_mgr = &mSystemPauseMgr;
        params._50 = 0;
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
        params._30 = 1;
        params.app_def_path = "AIDef_Game.product.byml";
        params.system_pause_mgr = &mSystemPauseMgr;
        params._50 = 0;
        ksys::InitializeApp(params);

        mKingSystemHeap->adjust();

        if (ksys::act::Attention::instance())
            ksys::act::Attention::instance()->setSomeFn(&uking::act::checkActorHasTagCanGetPouchCb);

        mState = static_cast<u8>(State::_5);
        break;
    }

    case State::_5: {
        mState = static_cast<u8>(State::_6);
        break;
    }

    case State::_6: {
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
            mCameraMgrTaskParam._8 = 3;

            sead::TaskBase::CreateArg arg_ = arg;
            arg_.instance_cb = ksys::vlt::CameraMgrTask::setInstance_;
            sead::TaskBase* task = mTaskMgr->createTaskSync(arg_);
            sead::DynamicCast<ksys::vlt::CameraMgrTask>(task);
        }

        void* camera = cam::createDefaultCamera(nodeAt(uking::sCameraMapOwner, 0x178),
                                                "DefaultCamera", mHeapArray.getPrimaryHeap());
        if (camera) {
            *reinterpret_cast<f32*>(reinterpret_cast<uintptr_t>(camera) + 0x6c) = 0.01f;
            cam::updateMatrix(camera);
        }

        {
            sead::ScopedCurrentHeapSetter setter(mHeapArray.getPrimaryHeap());
            void* layer_mgr = nodeAt(uking::sLayerMgrOwner, 0x170);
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
            _ZNK4sead8TaskBase16getMethodTreeMgrEv(this)->attachMethod(
                5, nodeAt(DebugBoardMgr::instance(), 0x43f0));
            _ZNK4sead8TaskBase16getMethodTreeMgrEv(this)->attachMethod(
                5, nodeAt(uking::sLayerMethodTreeOwner, 0xe0));
            _ZNK4sead8TaskBase16getMethodTreeMgrEv(this)->attachMethod(
                8, nodeAt(uking::sLayerMethodTreeOwner, 0x178));
            if (uking::sUIMethodTreeOwner) {
                auto* ui_method_tree_mgr = *reinterpret_cast<sead::MethodTreeMgr**>(
                    reinterpret_cast<uintptr_t>(uking::sUIMethodTreeOwner) + 0xd10);
                auto* cs = reinterpret_cast<sead::CriticalSection*>(
                    reinterpret_cast<uintptr_t>(ui_method_tree_mgr) + 8);
                cs->lock();
                ui_method_tree_mgr->attachMethod(8, nodeAt(uking::sUIMethodTreeOwner, 0xc78));
                cs->unlock();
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
