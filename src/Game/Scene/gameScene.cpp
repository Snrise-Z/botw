#include "Game/Scene/gameScene.h"

#include <container/seadSafeArray.h>
#include <gfx/seadViewport.h>
#include <heap/seadExpHeap.h>
#include <math/seadVector.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>

#include "Game/AOC/aocChampionBalladManager.h"
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/AutoPlacement/AutoPlacementFlowMgr.h"
#include "Game/Cooking/cookManager.h"
#include "Game/E3Mgr.h"
#include "Game/NXArgs.h"
#include "Game/UI/uiFadeProgress.h"
#include "KingSystem/ActorSystem/actActorLimiter.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/BasicProfiler.h"
#include "KingSystem/System/KingEditor.h"

// TODO: engine classes that have not been decompiled yet. Only the API used by GameScene is
// declared here for now.
namespace ksys::act {
class ActorHeapUtil {
public:
    static void createInstance(sead::Heap* heap);
    static void deleteInstance();
};
class DropMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init(int capacity, sead::Heap* heap);
};
class BaseProcMgr {
public:
    static BaseProcMgr* instance();
    u32 _178;  // 0x178
};
void resetRemainsBGCameraStatics();
void setGetDemoHandler(void* handler);
void setCheckWeaponFreeSlotHandlerA(void* handler);
void setCheckWeaponFreeSlotHandlerB(void* handler);
}  // namespace ksys::act

namespace ksys {
class SaveSystem {
public:
    static void requestReload();
    static void calc();
    static bool isFirstLaunch();
};

namespace frm {
class ErrorViewerTask {
public:
    static void pushBackDrawMethods();
    static void registerNfpCallbacks();
};
}  // namespace frm

class PerformanceMgrNx {
public:
    static void printPerformanceForConfiguration_(int a);
    static void setCPUPerformance1122MHz();
};
}  // namespace ksys

namespace uking {
class DungeonPackMgr {
public:
    static void createInstance(sead::Heap* heap);
};
class PlayerResetPosMgr {
public:
    static void createInstance(sead::Heap* heap);
};
class Resetter {
public:
    static void createInstance(sead::Heap* heap);
    static void init();
};
class EnemyHideMgr {
public:
    static void createInstance(sead::Heap* heap);
};
class MagneMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init();
};
class TerrainScene {
public:
    static void createInstance(sead::Heap* heap);
    static void init(sead::Heap* heap);
};
class RuneMgr {
public:
    static void createInstance(sead::Heap* heap);
};
class StasisMgr {
public:
    static void createInstance(sead::Heap* heap);
};
class IceMakerMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init();
};
class AmiiboMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init();
};
class PlayerCarryBoxMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init(sead::Heap* heap);
};
class GameOverPosMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init();
    static void deleteInstance();
};
class AreaLocationMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init(sead::Heap* heap);
};
class BgmCtrl {
public:
    static void createInstance(sead::Heap* heap);
};
class ResidentActorMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init(sead::Heap* heap);
};
class CreatePlayerTrashActorMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init();
};
class DebugBoardMgr {
public:
    static void calc();
};
class MaskController {
public:
    static MaskController* instance();
    void calc();
};
class ControllerEnableMgr {
public:
    static ControllerEnableMgr* instance();
    void calc();
};

namespace act {
void* getDemoHandler();
}

namespace ui {
class Manager {
public:
    static void createInstance(sead::Heap* heap);
    static void init(sead::Heap* heap);
};
class OnUiActorMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init(sead::Heap* heap);
};
class TipsMgr {
public:
    static void createInstance(sead::Heap* heap);
    static void init(sead::Heap* heap);
};
sead::Heap* createUiHeap(sead::Heap* heap);
sead::Heap* getHeap();
void* checkWeaponFreeSlotImpl();
}  // namespace ui

void initStageChangeRequestStrings();
void setSomePosition(const sead::Vector3f& pos);

class SceneMgr {
public:
    static void nullsub_2605();
};
}  // namespace uking

namespace eui {
class ScreenMgr {
public:
    static void loadScreenImpl_(sead::Heap* heap, int id, signed char a, bool b, sead::Heap* c);
    static void unloadScreen(int id);
};
}  // namespace eui

namespace gsys {
class SystemTask {
public:
    static SystemTask* instance();
    void resetSomething(bool a);
};
}  // namespace gsys

namespace uking {

bool GameScene::sIsOpenWorldDemo{};
GameScene* GameScene::sInstance = nullptr;

// NON_MATCHING: the constructor performs the same member construction and sets up the event and
// the global scene pointer, but several engine classes used as members have not been decompiled
// yet (they are opaque here), so the inlined member setup and the draw-method registration differ.
GameScene::GameScene()
    : m_debug_status1("ステージ生成中", true), m_debug_status2("ステージ破棄中", true) {
    m_event.resetSignal();
    sInstance = this;
}

// NON_MATCHING: same teardown order as the original, but the cleanups of the three teardown
// pointers at 0x2a0/0x350/0x358 and the opaque member store layout cannot be reproduced exactly.
GameScene::~GameScene() {
    ksys::res::ResourceMgrTask::instance()->updateResourceArenasFlag8();

    if (ksys::act::GlobalParameter::instance()) {
        ksys::act::GlobalParameter::instance()->finalize();
        ksys::act::GlobalParameter::deleteInstance();
    }

    GameOverPosMgr::deleteInstance();
    SceneMgr::nullsub_2605();
    eui::ScreenMgr::unloadScreen(78);
    ksys::act::ActorHeapUtil::deleteInstance();

    m_258.task_mgr_heap->destroy();
    m_258.task_mgr_heap = nullptr;
    m_258.stage_binder_heap->destroy();
    m_258.stage_binder_heap = nullptr;
}

bool GameScene::ret0() {
    return false;
}

void GameScene::m11_null() {}

// NON_MATCHING: faithfully reproduces the subsystem initialization sequence. The E3 / DLC version
// checks (HardModeManager, ChampionBalladManager), the SaveSystem polling loop and the initial
// state machine swap are simplified, and most of the engine managers are still opaque declarations.
bool GameScene::initialize(sead::Heap* heap) {
    ksys::BasicProfiler::push("GameScene::initialize");

    m_120.flags0 = false;
    m_120.flags1 = false;

    m_task_mgr.setFlags(m_task_mgr.flags() | 2);

    ksys::act::resetRemainsBGCameraStatics();
    uking::initStageChangeRequestStrings();
    GameScene::setInstance2();
    GameScene::setInstance3();
    uking::setSomePosition(sead::Vector3f::zero);

    {
        ksys::res::LoadRequest request(0x2000, 1, false);
        m_env_handle.load("Env/env.genvb", &request, nullptr);
    }

    m_258.stage_binder_heap =
        sead::ExpHeap::create(0, "GameScene", heap, 8, sead::Heap::cHeapDirection_Forward, true);
    m_258.task_mgr_heap = sead::ExpHeap::create(0x1000, "ForStageBinder", m_258.stage_binder_heap,
                                                8, sead::Heap::cHeapDirection_Forward, true);

    m_task_mgr.init("GameScen TaskMgr", m_258.stage_binder_heap, nullptr, 0);

    heap = m_258.stage_binder_heap;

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
    Resetter::init();

    EnemyHideMgr::createInstance(heap);

    MagneMgr::createInstance(heap);
    MagneMgr::init();

    ksys::act::ActorHeapUtil::createInstance(heap);

    E3Mgr::createInstance(heap);

    aoc::HardModeManager::createInstance(heap);
    aoc::HardModeManager::instance()->init(heap);

    aoc::ChampionBalladManager::createInstance(heap);
    aoc::ChampionBalladManager::instance()->init();

    if (E3Mgr::instance() && !E3Mgr::instance()->isDemoMode()) {
        ksys::PerformanceMgrNx::printPerformanceForConfiguration_(0);
        ksys::PerformanceMgrNx::setCPUPerformance1122MHz();
    }

    act::DamageInfoMgr::createInstance(heap);
    act::DamageInfoMgr::instance()->init(heap);

    CookingMgr::createInstance(heap);
    CookingMgr::instance()->init(heap);

    TerrainScene::createInstance(heap);
    TerrainScene::init(heap);

    ksys::act::ActorLimiter::createInstance(heap);
    ksys::act::ActorLimiter::instance()->init(
        heap, sead::SafeArray<int, 8>{{0, 0xa, 0x14000000, 0xa, 1, 0xa, 0xf, 0xa}});

    RuneMgr::createInstance(heap);
    StasisMgr::createInstance(heap);

    IceMakerMgr::createInstance(heap);
    IceMakerMgr::init();

    AmiiboMgr::createInstance(heap);
    AmiiboMgr::init();

    ksys::act::DropMgr::createInstance(heap);
    ksys::act::DropMgr::init(0x40, heap);

    PlayerCarryBoxMgr::createInstance(heap);
    PlayerCarryBoxMgr::init(heap);

    GameOverPosMgr::createInstance(heap);
    GameOverPosMgr::init();

    AreaLocationMgr::createInstance(heap);
    AreaLocationMgr::init(heap);

    BgmCtrl::createInstance(heap);

    ResidentActorMgr::createInstance(heap);
    ResidentActorMgr::init(heap);

    sead::Heap* ui_heap = ui::createUiHeap(heap);
    ui::Manager::createInstance(ui_heap);
    ui::Manager::init(ui_heap);

    eui::ScreenMgr::loadScreenImpl_(heap, 0x1e, 0, false, nullptr);

    ui::OnUiActorMgr::createInstance(heap);
    ui::OnUiActorMgr::init(heap);

    act::CreatePlayerEquipActorMgr::createInstance(heap);
    act::CreatePlayerEquipActorMgr::instance()->init();

    CreatePlayerTrashActorMgr::createInstance(heap);
    CreatePlayerTrashActorMgr::init();

    ui::TipsMgr::createInstance(heap);
    ui::TipsMgr::init(heap);

    nxargs::createInstance(heap);
    nxargs::instance()->init(heap);

    ksys::BasicProfiler::pop("InitializeSubSystem");

    GameScene::initializeGraphicsLayer_();

    ksys::frm::ErrorViewerTask::pushBackDrawMethods();
    ksys::frm::ErrorViewerTask::registerNfpCallbacks();

    ksys::act::setGetDemoHandler(reinterpret_cast<void*>(&uking::act::getDemoHandler));
    ksys::act::setCheckWeaponFreeSlotHandlerA(
        reinterpret_cast<void*>(&uking::ui::checkWeaponFreeSlotImpl));
    ksys::act::setCheckWeaponFreeSlotHandlerB(
        reinterpret_cast<void*>(&uking::ui::checkWeaponFreeSlotImpl));

    m_838.flags = 0;

    ksys::act::BaseProcMgr::instance()->_178 = 1;

    DebugBoardMgr::calc();

    if (MaskController::instance())
        MaskController::instance()->calc();

    if (ControllerEnableMgr::instance())
        ControllerEnableMgr::instance()->calc();

    if (gsys::SystemTask::instance())
        gsys::SystemTask::instance()->resetSomething(false);

    sead::Viewport viewport(0, 0, 1, 1);

    ksys::res::ResourceMgrTask::instance()->callStubbedFunctionOnArenas();

    ksys::SaveSystem::requestReload();
    while (!ksys::SaveSystem::isFirstLaunch()) {
        ksys::SaveSystem::calc();
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(1));
    }

    ksys::res::ResourceMgrTask::instance()->updateResourceArenasFlag8();

    initGlobalParamE3TipsActorAndPlacement();

    if (E3Mgr::instance())
        E3Mgr::instance()->_auto3();

    ksys::res::ResourceMgrTask::instance()->controlField9c0d88(true);

    ksys::BasicProfiler::pop("GameScene::initialize");

    return true;
}

}  // namespace uking
