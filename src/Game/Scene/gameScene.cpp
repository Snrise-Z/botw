#include "Game/Scene/gameScene.h"

#include <gfx/seadViewport.h>
#include <heap/seadExpHeap.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>

#include "Game/AOC/aocChampionBalladManager.h"
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/Area/AreaLocationMgr.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/IceMakerMgr.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/Actor/actPlayerTrashCreateMgr.h"
#include "Game/Amiibo/amiiboMgr.h"
#include "Game/AutoPlacement/AutoPlacementFlowMgr.h"
#include "Game/Cooking/cookManager.h"
#include "Game/DungeonPackMgr.h"
#include "Game/E3Mgr.h"
#include "Game/EnemyHideMgr.h"
#include "Game/Framework/frmErrorViewerTask.h"
#include "Game/GameOverPosMgr.h"
#include "Game/MagneMgr.h"
#include "Game/NXArgs.h"
#include "Game/OnUiActorMgr.h"
#include "Game/PlayerResetPosMgr.h"
#include "Game/RuneMgr.h"
#include "Game/Save/SaveSystem.h"
#include "Game/Scene/Resetter.h"
#include "Game/Scene/ResidentActorMgr.h"
#include "Game/Scene/SceneMgr.h"
#include "Game/Scene/TerrainScene.h"
#include "Game/Sound/BgmCtrl.h"
#include "Game/StasisMgr.h"
#include "Game/UI/uiFadeProgress.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiTipsMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLimiter.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actDropMgr.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/BasicProfiler.h"
#include "KingSystem/System/ControllerEnableMgr.h"
#include "KingSystem/System/DebugBoardMgr.h"
#include "KingSystem/System/MaskController.h"
#include "KingSystem/System/PerformanceMgrNx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

#include <gsys/gsysSystemTask.h>
#include <nn/err.h>

#include <new>

namespace {
void destroyVirtualObject(void* object) {
    if (!object)
        return;
    auto** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(void*)>(vtable[3])(object);
}
}  // namespace

namespace uking {
bool GameScene::sIsOpenWorldDemo{};
bool GameScene::sIsOpenWorldDemoForced{};
GameScene* GameScene::sInstance = nullptr;

bool GameScene::ret0() {
    return false;
}

void GameScene::m11_null() {}

// NON_MATCHING: identical member construction, draw method setup and event/instance stores; the
// compiler emits the inlined message transceiver constructor and the draw method delegate stores
// with a different instruction schedule. The open-world-demo flag is kept in GameScene's static
// instead of the equivalent field of the game configuration singleton.
GameScene::GameScene()
    : mMessageTransceiver(this), mDebugStatus1("ステージ生成中", 0),
      mDebugStatus2("ステージ破棄中", 0), mEvent(true) {
    // The original stores this flag into a game configuration singleton.
    sIsOpenWorldDemo = true;

    sb::init(&mDrawMethods, 3, mDrawMethods.getStorage());

    struct DrawMethodSetup {
        const char* name;
        void (GameScene::*function)(s32);
    };
    static const DrawMethodSetup setups[] = {
        {"GameScene_Layout", &GameScene::drawLayoutScene},
        {"Ksys_DrawScene", &GameScene::drawKsysScene},
        {"GameScene_Debug", &GameScene::drawDebugSceneStubbed},
    };

    auto& methods = mDrawMethods.getDrawMethods();
    for (s32 i = 0; i < 3 && i < methods.size(); ++i) {
        auto* method = methods[i];
        method->mName = setups[i].name;
        method->mType = 2;
        new (method->_3c) DrawMethodFunction(this, setups[i].function);
    }

    mEvent.resetSignal();
    sInstance = this;
}

// NON_MATCHING: same destruction order and effects; the compiler emits the inlined member
// destructors (message transceiver, task manager, event, statuses) with a different schedule.
GameScene::~GameScene() {
    ksys::res::ResourceMgrTask::instance()->updateResourceArenasFlag8();

    if (ksys::act::GlobalParameter::instance()) {
        ksys::act::GlobalParameter::instance()->finalize();
        ksys::act::GlobalParameter::deleteInstance();
    }

    GameOverPosMgr::deleteInstance();
    SceneMgr::instance()->nullsub_2605();
    eui::ScreenMgr::instance()->unloadScreen(78);
    ksys::act::ActorHeapUtil::deleteInstance();

    destroyVirtualObject(_2a0);
    _2a0 = nullptr;
    destroyVirtualObject(_350);
    destroyVirtualObject(_358);

    if (mStageBinderHeap) {
        mStageBinderHeap->destroy();
        mStageBinderHeap = nullptr;
    }
    if (mStageHeap) {
        mStageHeap->destroy();
        mStageHeap = nullptr;
    }
}

// NON_MATCHING: identical subsystem creation sequence and arguments; the compiler schedules the
// inlined state machine construction and the manager initialisation differently.
bool GameScene::initialize(const InitArg& arg) {
    ksys::BasicProfiler::push("GameScene::initialize");

    _120 = 0;
    _121 = 0;
    sIsOpenWorldDemo = false;
    sIsOpenWorldDemoForced = false;
    _948 |= 2;

    act::resetRemainsBGCameraStatics();
    initStageChangeRequestStrings();
    GameScene::setInstance2();
    GameScene::setInstance3();
    setSomePosition(sead::Vector3f::zero);

    {
        ksys::res::LoadRequest request(0x2000, 1, false);
        request.mRequester = "GameScene";
        mEnvHandle.load("Env/env.genvb", &request, nullptr);
    }

    mStageHeap = sead::ExpHeap::create(0, "GameScene", arg.heap, 8,
                                       sead::Heap::cHeapDirection_Forward, true);
    mStageBinderHeap = sead::ExpHeap::create(0x1000, "ForStageBinder", mStageHeap, 8,
                                             sead::Heap::cHeapDirection_Forward, true);
    mTaskMgr.init("GameScen TaskMgr", mStageHeap, nullptr, 17);

    sead::Heap* heap = mStageHeap;
    ksys::BasicProfiler::push("InitializeSubSystem");

    AutoPlacementFlowMgr::createInstance(heap);
    AutoPlacementFlowMgr::instance()->init(heap);
    ui::FadeProgress::createInstance(heap);
    ui::FadeProgress::instance()->init();
    DungeonPackMgr::createInstance(heap);
    act::PlayerInfo::createInstance(heap);
    act::PlayerInfo::instance()->init();
    PlayerResetPosMgr::createInstance(heap);
    Resetter::createInstance(heap);
    Resetter::instance()->init();
    EnemyHideMgr::createInstance(heap);
    MagneMgr::createInstance(heap);
    MagneMgr::instance()->init();
    ksys::act::ActorHeapUtil::createInstance(heap);
    E3Mgr::createInstance(heap);

    if (ksys::aoc::Manager::instance()) {
        if (ksys::aoc::Manager::instance()->hasAoc2()) {
            aoc::HardModeManager::createInstance(heap);
            aoc::HardModeManager::instance()->init(heap);
            if (ksys::aoc::Manager::instance()->hasAoc3()) {
                aoc::ChampionBalladManager::createInstance(heap);
                aoc::ChampionBalladManager::instance()->init();
            }
        }
    }

    if (!E3Mgr::instance() || !E3Mgr::instance()->isDemoMode()) {
        sead::PerformanceMgrNx::printPerformanceForConfiguration_(0);
        sead::PerformanceMgrNx::setCPUPerformance1122MHz();
    }

    act::DamageInfoMgr::createInstance(heap);
    act::DamageInfoMgr::instance()->init(heap);
    CookingMgr::createInstance(heap);
    CookingMgr::instance()->init(heap);
    TerrainScene::createInstance(heap);
    TerrainScene::instance()->init(heap);
    ksys::act::ActorLimiter::createInstance(heap);
    ksys::act::ActorLimiter::instance()->init(heap, {{10, 10, 10, 20, 1, 10, 15, 10}});
    RuneMgr::createInstance(heap);
    StasisMgr::createInstance(heap);
    IceMakerMgr::createInstance(heap);
    IceMakerMgr::instance()->init(heap);
    AmiiboMgr::createInstance(heap);
    AmiiboMgr::instance()->init(heap);
    ksys::act::DropMgr::createInstance(heap);
    ksys::act::DropMgr::instance()->init(0x40, heap);
    PlayerCarryBoxMgr::createInstance(heap);
    PlayerCarryBoxMgr::instance()->init(heap);
    GameOverPosMgr::createInstance(heap);
    GameOverPosMgr::instance()->init();
    AreaLocationMgr::createInstance(heap);
    AreaLocationMgr::instance()->init(heap);
    BgmCtrl::createInstance(heap);
    ResidentActorMgr::createInstance(heap);
    ResidentActorMgr::instance()->init(heap);

    sead::Heap* ui_heap = ui::createUiHeap(heap);
    ui::Manager::createInstance(heap);
    ui::Manager::instance()->init(ui_heap);
    eui::ScreenMgr::instance()->loadScreenImpl_(ui::getHeap(), 0x4e, 1, false, nullptr);

    sead::Heap* on_ui_heap = sead::ExpHeap::create(0xa00000, "OnUiActorMgr", heap, 8,
                                                   sead::Heap::cHeapDirection_Forward, false);
    OnUiActorMgr::createInstance(on_ui_heap);
    OnUiActorMgr::instance()->init(on_ui_heap);
    on_ui_heap->adjust();
    if (OnUiActorMgr::instance())
        nullsub_2647();

    if (act::CreatePlayerEquipActorMgr::createInstance(heap))
        act::CreatePlayerEquipActorMgr::instance()->init();
    if (CreatePlayerTrashActorMgr::createInstance(heap))
        CreatePlayerTrashActorMgr::instance()->init();

    ui::TipsMgr::createInstance(heap);
    ui::TipsMgr::instance()->init(heap);
    nxargs::createInstance(heap);
    nxargs::instance()->init(heap);

    ksys::BasicProfiler::pop("InitializeSubSystem");

    initializeGraphicsLayer_();

    frm::ErrorViewerTask::instance()->pushBackDrawMethods();
    frm::ErrorViewerTask::instance()->registerNfpCallbacks();

    ksys::act::setGetDemoHandler(reinterpret_cast<void*>(&act::getDemoHandler));
    ksys::act::setCheckWeaponFreeSlotHandlerB(
        reinterpret_cast<void*>(&ui::checkWeaponFreeSlotImpl));
    ksys::act::setCheckWeaponFreeSlotHandlerA(
        reinterpret_cast<void*>(&ui::checkWeaponFreeSlotImpl));

    _840 = 0;
    ksys::act::BaseProcMgr::instance()->setUnk4(1);

    DebugBoardMgr::instance()->calc();
    if (MaskController::instance())
        MaskController::instance()->calc();
    if (ControllerEnableMgr::instance())
        ControllerEnableMgr::instance()->calc();
    if (gsys::SystemTask::instance())
        gsys::SystemTask::instance()->__auto0(0);

    sead::Viewport viewport(0, 0, 1, 1);

    ksys::res::ResourceMgrTask::instance()->callStubbedFunctionOnArenas();

    auto* save_system = SaveSystem::instance();
    save_system->requestReload();
    if ((u32(save_system->getState()) | 1) == 7) {
        do {
            save_system->calc();
            sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(100));
        } while ((u32(save_system->getState()) | 1) == 7);
    }

    const bool first_launch = save_system->isFirstLaunch();

    if (ksys::aoc::Manager::instance() && ksys::aoc::Manager::instance()->hasVersionError())
        nn::err::ShowUnacceptableAddOnContentVersionError();

    if (!first_launch) {
        mMessageTransceiver.changeState(&sStageMgrState);
    } else if (E3Mgr::instance() && E3Mgr::instance()->isDemoMode()) {
        mMessageTransceiver.changeState(&sNewSaveState);
    } else {
        sNewSaveStateRequested = true;
        mMessageTransceiver.changeState(&sNewSaveState);
    }

    initGlobalParamE3TipsActorAndPlacement();

    static EditorComponent editor_component;
    ksys::KingEditor::instance()->registerComponent(&editor_component);

    if (E3Mgr::instance())
        E3Mgr::instance()->_auto3();

    ksys::res::ResourceMgrTask::instance()->controlField9c0d88(true);

    ksys::BasicProfiler::pop("GameScene::initialize");

    return true;
}

}  // namespace uking
