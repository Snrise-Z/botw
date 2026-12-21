#include "KingSystem/ksys.h"

#include <devenv/seadRegionLanguageMgr.h>
#include <gsys/gsysParticleMgr.h>
#include <heap/seadExpHeap.h>
#include <heap/seadFrameHeap.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>
#include <thread/seadThread.h>

#include "Game/SystemPauseMgr.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actBaseProcCreateTaskSelector.h"
#include "KingSystem/ActorSystem/actBaseProcInitializer.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Framework/frmFramework.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Graphics/Graphics.h"
#include "KingSystem/Graphics/gfxSystemTask.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Mii/miiNFP.h"
#include "KingSystem/Physics/System/physPhysicsMemSys2.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Quest/qstManager.h"
#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resGameResourceSystem.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceArchive.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/Account.h"
#include "KingSystem/System/BasicProfiler.h"
#include "KingSystem/System/CurrentResNameMgr.h"
#include "KingSystem/System/GameConfig.h"
#include "KingSystem/System/HavokWorkerMgr.h"
#include "KingSystem/System/KingEditor.h"
#include "KingSystem/System/OverlayArenaSystem.h"
#include "KingSystem/System/Patrol.h"
#include "KingSystem/System/Revision.h"
#include "KingSystem/System/StarterPackMgr.h"
#include "KingSystem/System/SystemState.h"
#include "KingSystem/System/Terminal.h"
#include "KingSystem/System/UI/LayoutResourceMgr.h"
#include "KingSystem/System/UI/euiFontMgr.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/Thread/MessageDispatcher.h"
#include "KingSystem/World/worldManager.h"

namespace ksys {

bool sIsGameOver = false;
bool sIsGenStage = false;

bool isGameOver() {
    return sIsGameOver;
}

void setIsGameOver(bool is_game_over) {
    sIsGameOver = is_game_over;
}

bool isGenStage() {
    return sIsGenStage;
}

void setIsGenStage(bool is_gen_stage) {
    sIsGenStage = is_gen_stage;
}

s32 getSceneStatus() {
    return sSystemState.sceneStatus;
}

void updateInitialCameraPosMaybe(const sead::Vector3f& pos) {
    sSystemState.initialCameraPos = pos;
}

void initGameScene() {}

void initBaseProcMgr(sead::Heap* heap) {
    sead::ScopedCurrentHeapSetter setter(heap);

    act::BaseProcMgr::createInstance(heap);
    act::BaseProcCreateTaskSelector::createInstance(heap);
    auto* worker_mgr = HavokWorkerMgr::instance();

    act::BaseProcInitializerArgs args{};
    args.queue_size = 1024;
    args.thread_name = "ActorCreate";
    args.task_selector = &act::BaseProcCreateTaskSelector::instance()->getDelegate();
    act::BaseProcMgr::instance()->init(
        heap, u32(act::JobType::Invalid), sead::ThreadMgr::instance()->getMainThread()->getId(),
        worker_mgr->getWorkerThreadId(1), worker_mgr->getWorkerThreadId(2), args);

    act::BaseProcMgr::sConstant0 = u32(act::JobType::PreCalc);
    act::BaseProcMgr::sConstant1 = u32(act::JobType::Calc1);
    act::BaseProcMgr::sConstant2 = u32(act::JobType::Calc2);
    act::BaseProcMgr::sConstant4 = u32(act::JobType::Calc4);
}

/// Default region/language mask used when the mask file cannot be read.
const char* sDefaultRegionLangMask = "JPja USen USes USfr EUen EUes EUfr EUde EUit";

// NON_MATCHING: the InitArg and the heap-name SafeString temporary the original reuses overlap on
// the stack, while here the compiler assigns them different slots; the calls and stored values are
// identical.
void createRegionLanguageMgr(sead::Heap* parent_heap) {
    sead::Heap* heap = sead::ExpHeap::create(0, "RegionLanguageMgr", parent_heap, 8,
                                             sead::Heap::cHeapDirection_Forward, false);
    sead::RegionLanguageMgr::createInstance(heap);

    sead::RegionLanguageMgr::InitArg arg;
    arg.mDefaultMaskStr = sDefaultRegionLangMask;
    arg.mRegionLanguageMaskFilePath = "System/RegionLangMask.txt";
    arg.mDebugConfigFilePath = "Debug/RegionLangConfig.txt";
    arg.mHeap = heap;
    sead::RegionLanguageMgr::instance()->initialize(arg);

    heap->adjust();
}

// NON_MATCHING: only the bool normalisation of the final !parseVersion() result differs (the
// early-return path here shares the normalisation tail instead of returning 1 directly); the logic
// is identical.
bool checkPreInitializeResourcesStillLoading() {
    if (!StarterPackMgr::instance()->bootupGraphicsPackReady())
        return true;
    if (!StarterPackMgr::instance()->bootupPacksReady())
        return true;

    if (!ui::LayoutResourceMgr::instance()->checkLangFontReady())
        return true;
    if (!ui::LayoutResourceMgr::instance()->checkExtraLangFontsReady())
        return true;
    if (!ui::LayoutResourceMgr::instance()->checkVersionReady())
        return true;

    return !aoc::Manager::instance()->parseVersion();
}

void deleteInstanceForNFPAwarenessAndKingEditor() {
    sSystemState.kingEditorRes.requestUnload2();
    mii::NFP::instance()->quitThread();
    act::Awareness::deleteInstance();
    KingEditor::deleteInstance();
}

void waitForResourceCreation1() {
    if (map::PlacementMgr::instance())
        map::PlacementMgr::instance()->mCachedTraverseTreeIndex = -1;

    if (phys::System::instance())
        phys::System::instance()->waitForResourceCreation();

    if (Graphics::instance())
        Graphics::instance()->waitForResourceCreation();
}

// NON_MATCHING: the stack slot assignment for the two boolean arguments differs (the original
// keeps the forwarded flag at sp+8 and the unused status flag at sp+0, while here the compiler
// reuses different slots and a smaller frame); the calls, conditions and stored values are
// identical.
void gameScenePreCalc_(bool is_something) {
    ++sSystemState.frameCount;

    res::ResourceMgrTask::instance()->requestCalc();
    act::ActorSystem::instance()->submitReqCallAutoPlacementMgrFn();

    bool field30;
    OverlayArenaSystem::instance()->__auto0(is_something);
    res::GameResourceSystem::instance()->stopCompactionIfTooLongField30(&field30);

    if (sSystemState.sceneStatus == 4) {
        Graphics::instance()->__auto1();
    } else if (sSystemState.initState != 7) {
        if (sSystemState.initState == 0)
            act::BaseProcMgr::instance()->setEnableExtraJobPush(true);

        Graphics::instance()->__auto1();
        CameraMgr::instance()->preCalc();
        evt::Manager::instance()->patrolPreCalc();
    }

    initSomeTerrainStuff();
}

void CalcMessageDispatcher() {
    if (sSystemState.initState != 7 && sSystemState.initState != 0)
        return;

    MessageDispatcher::instance()->update();

    gdt::Manager* mgr = gdt::Manager::instance();
    mgr->mBitFlags.set(gdt::Manager::BitFlag::ImmediateFlagIncrements);
    mgr->mParam.setPropagateParam1Changes(true);
    mgr->mParamBypassPerm.setPropagateParam1Changes(true);

    act::BaseProcMgr::instance()->processExtraJobsDirectly(act::JobType::AfterMessageDispatch, -1,
                                                           false);

    mgr = gdt::Manager::instance();
    mgr->mBitFlags.reset(gdt::Manager::BitFlag::ImmediateFlagIncrements);
    mgr->mParam.setPropagateParam1Changes(false);
    mgr->mParamBypassPerm.setPropagateParam1Changes(false);
}

void CalcWorldMgr() {
    if (!act::BaseProcMgr::instance())
        return;

    if (world::Manager::instance())
        world::Manager::instance()->clearArray();

    if (act::BaseProcMgr::instance()->isSpecialJobType(act::JobType::PreCalc))
        return;

    if (!world::Manager::instance())
        return;

    world::Manager::instance()->calc1(nullptr);
    world::Manager::instance()->calc2(nullptr);
    world::Manager::instance()->calc3(nullptr);
}

void CalcParticleAndBaseProcMgr() {
    gsys::ParticleMgr* mgr = gsys::ParticleMgr::instance();
    mgr->mFlags.set(gsys::ParticleMgr::Flag::ManualCalc);
    mgr->manualCalcEmitter();

    if (sSystemState.sceneStatus != 2)
        act::BaseProcMgr::instance()->calc();

    evt::Manager::instance()->stubbed();
}

void CalcQuestAndEventAndActorDeleteOrPreload() {
    if (!act::BaseProcMgr::instance())
        return;

    if (invokeAutoPlacementInvoker())
        calcQuestAndEventScreens();

    if (!act::BaseProcMgr::instance()->isSpecialJobType(act::JobType::PreCalc)) {
        if (qst::Manager::instance())
            qst::Manager::instance()->calc();
        MessageDispatcher::instance()->update();
    }

    calcEventManagersAndPreDelete();
}

// NON_MATCHING: the loads of the two boolean arguments and the requester string are scheduled in
// a different order; the calls, stored values and conditions are identical.
sead::ArchiveRes* loadSystemResource(const SystemResourceLoadArg& arg,
                                     const sead::SafeString& name) {
    sead::FixedSafeString<1024> path;
    path.format("%s%s", "System", name.cstr());

    res::ResourceMgrTask::DirectLoadArg load_arg{};
    load_arg.req.mPath = path;
    load_arg.req.mIsOnDemandLoad = true;
    load_arg.req.mLoadDataAlignment = arg.load_data_alignment;
    load_arg.req.mRequester = "ksys_cpp";
    load_arg.heap = util::getHeapOrCurrentHeap(arg.heap);

    sead::DirectResource* resource = res::ResourceMgrTask::instance()->load(load_arg);
    return sead::DynamicCast<sead::ArchiveRes>(resource);
}

// NON_MATCHING: register allocation (the vtable pointer and heap live in different registers) and
// the materialisation of the load argument's constant fields differ; the calls, stored values and
// conditions are identical.
void initGsysSystemTask(const InitParams& params) {
    BasicProfiler::push("gsys::SystemTask");

    sead::Heap* heap = sead::ExpHeap::create(0, "Resources(AGL+GSys+KSys)", params.king_sys_heap, 8,
                                             sead::Heap::cHeapDirection_Forward, false);

    gfx::SystemTaskParam task_param{};
    task_param.mParent = params.root_task;
    task_param.mHeap = params.king_sys_heap;
    task_param.mDebugHeap = util::getDebugHeap() ? util::getDebugHeap() : util::getDebugHeap2();
    task_param.mFrameWorkerMgr = HavokWorkerMgr::instance();
    task_param.mEnableDebugHeap = false;

    auto* factory = new (heap, 8) res::EntryFactory<res::Archive>();
    res::registerEntryFactory(factory, "sarc");

    SystemResourceLoadArg load_arg = {{}, 0, nullptr, 0x20, 0x1000, 0, 0, 0, 0, 0, 1, {}, 0};

    {
        sead::ScopedCurrentHeapSetter setter(heap);

        task_param.mResource = loadSystemResource(
            load_arg, sead::FormatFixedSafeString<1024>("/Agl/agl_resource.%s.%s", "Nin_NX_NVN",
                                                        "release.sarc"));
        task_param.mSystemResource = loadSystemResource(
            load_arg, sead::FormatFixedSafeString<1024>("/GSys/gsys_resource.%s.%s", "Nin_NX_NVN",
                                                        "release.sarc"));
        task_param.mAppResource = loadSystemResource(
            load_arg,
            sead::FormatFixedSafeString<1024>("/KSys/U-King.%s.%s", "Nin_NX_NVN", "release.sarc"));
    }

    heap->adjust();
    gfx::createGsysSystemTask(task_param, params.framework);

    BasicProfiler::pop("gsys::SystemTask");
    res::ResourceMgrTask::instance()->initTexHandleMgr();
    sSystemState.debugHeap = params.debug_heap;
}

// NON_MATCHING: register allocation and instruction scheduling differ throughout, and the
// original passes an unused heap register to LayoutResourceMgr::init and loadVersion; the calls,
// stored values and conditions are identical.
void preInitializeApp(const InitParams& params) {
    BasicProfiler::Scope profiler_scope("ksys::PreInitializeApp");

    sSystemState.framework = sead::DynamicCast<frm::Framework>(params.framework);

    sead::Heap* debug_heap = params.debug_heap;
    if (!debug_heap)
        debug_heap = util::getDebugHeap2();
    const bool has_debug_heap = debug_heap != nullptr;

    if (has_debug_heap) {
        BasicProfiler::Scope profiler_scope("Patrol");
        Patrol::createInstance(debug_heap);
    }

    {
        BasicProfiler::Scope profiler_scope("Account");
        sead::Heap* heap = sead::ExpHeap::create(0, "Account", params.king_sys_heap, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
        Account::createInstance(heap);
        Account::instance()->init(heap);
        heap->adjust();
    }

    {
        BasicProfiler::Scope profiler_scope("Terminal");
        Terminal::createInstance(has_debug_heap ? debug_heap : params.king_sys_heap);
    }

    {
        BasicProfiler::Scope profiler_scope("GlobalMessage");
        sead::Heap* heap = sead::FrameHeap::create(0, "GlobalMessage", params.king_sys_heap, 8,
                                                   sead::Heap::cHeapDirection_Forward, false);
        MessageDispatcher::createInstance(heap);
        MessageDispatcher::InitArg arg{
            /* num1 */ 3000,
            /* num2 */ 3000,
            /* num_bools */ 10000,
            /* set_instance */ true,
        };
        MessageDispatcher::instance()->init(arg, heap);
        heap->adjust();
    }

    {
        BasicProfiler::Scope profiler_scope("ActorSystem");
        sead::Heap* heap = sead::FrameHeap::create(0, "ActorSystem", params.king_sys_heap, 8,
                                                   sead::Heap::cHeapDirection_Forward, false);
        act::ActorSystem::createInstance(heap);
        act::ActorSystem::instance()->allocEmergencyHeap(heap);
        heap->adjust();
    }

    {
        BasicProfiler::Scope profiler_scope("Physics Memory System");
        sead::Heap* heap = sead::FrameHeap::create(0, "Physics Memory System", params.king_sys_heap,
                                                   8, sead::Heap::cHeapDirection_Forward, false);
        heap->enableLock(true);
        phys::System::createInstance(heap);
        phys::System::instance()->initMemorySystem(heap, params.debug_heap);
        PhysicsMemSys2::init(heap);
        heap->adjust();
    }

    {
        BasicProfiler::Scope profiler_scope("CurrentResNameMgr");
        sead::Heap* heap = sead::ExpHeap::create(0, "CurrentResNameMgr", params.king_sys_heap, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
        CurrentResNameMgr::createInstance(heap);
        CurrentResNameMgr::instance()->init(heap);
        heap->adjust();
    }

    {
        BasicProfiler::Scope profiler_scope("HavokWorkerMgr");
        sead::Heap* heap = sead::ExpHeap::create(0, "HavokWorkerMgr", params.king_sys_heap, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
        sead::ScopedCurrentHeapSetter heap_setter(heap);
        HavokWorkerMgr::createInstance(heap);
        sead::WorkerMgr::InitializeArg arg;
        arg.thread_stack_sizes = {0x100000, 0x100000, 0x100000};
        HavokWorkerMgr::instance()->initialize(arg);
        heap->adjust();
    }

    {
        BasicProfiler::Scope profiler_scope("SoundResource");
        snd::SoundResource::createInstance(params.king_sys_heap);
        sead::Heap* sound_debug_heap =
            GameConfig::getInstance()->mDisableSoundDebugHeap ? nullptr : params.debug_heap;
        snd::SoundResource::instance()->init(params.king_sys_heap, sound_debug_heap, false);
    }

    {
        BasicProfiler::Scope profiler_scope("OverlayArenaSystem");
        sead::Heap* heap = sead::ExpHeap::create(0, "OverlayArenaSystem", params.king_sys_heap, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
        OverlayArenaSystem::createInstance(heap);
        OverlayArenaSystem::InitArg arg{params.system_pause_mgr};
        OverlayArenaSystem::instance()->init(arg, heap);
        heap->adjust();
    }

    {
        BasicProfiler::Scope profiler_scope("ResourceMgrTask");
        res::ResourceMgrTask::init(params);
    }

    if (has_debug_heap) {
        BasicProfiler::Scope profiler_scope("Revision");
        Revision::createInstance(debug_heap);
        Revision::instance()->init(debug_heap);
        Revision::instance()->loadInfo();
    }

    {
        BasicProfiler::Scope profiler_scope("RequestFontLoad");
        eui::FontMgr::createInstance(params.king_sys_heap);
        ui::LayoutResourceMgr::createInstance(params.king_sys_heap);
        ui::LayoutResourceMgr::instance()->init(params.king_sys_heap);
        ui::LayoutResourceMgr::instance()->loadLangFont(params.king_sys_heap);
        ui::LayoutResourceMgr::instance()->loadExtraLangFonts(params.king_sys_heap);
    }

    if (has_debug_heap) {
        BasicProfiler::Scope profiler_scope("Visualizer-shader");
        sead::ScopedCurrentHeapSetter heap_setter(debug_heap);

        res::ResourceMgrTask::DirectLoadArg arg{};
        arg.req.mPath = "System/Visualizer/shader.sharc";
        arg.req.mIsOnDemandLoad = false;
        arg.req.mLoadDataAlignment = 0x1000;
        arg.req.mRequester = "ksys.cpp";
        arg.heap = debug_heap;

        sead::DirectResource* shader = res::ResourceMgrTask::instance()->load(arg);
        sSystemState.visualizerShaderData =
            sead::DynamicCast<sead::DirectResource>(shader)->getRawData();

        arg.req.mPath = "System/Visualizer/shader.sharcb";
        sead::DirectResource* shader_b = res::ResourceMgrTask::instance()->load(arg);
        sSystemState.visualizerShaderDataB =
            sead::DynamicCast<sead::DirectResource>(shader_b)->getRawData();
    }

    {
        BasicProfiler::Scope profiler_scope("StarterPackMgr");
        sead::Heap* heap = sead::FrameHeap::create(0, "StarterPackMgr", params.king_sys_heap, 8,
                                                   sead::Heap::cHeapDirection_Forward, false);
        sead::ScopedCurrentHeapSetter heap_setter(heap);
        StarterPackMgr::createInstance(heap);
        StarterPackMgr::instance()->registerPackFactoryAndMakeOverlayArena(false);
        StarterPackMgr::instance()->loadBootupGraphicsPack();
        StarterPackMgr::instance()->loadBootupPacks();
        if (!util::getDebugHeap()) {
            StarterPackMgr::instance()->loadTitlePack();
            StarterPackMgr::instance()->loadTitleBGPacks();
        }
        heap->adjust();
    }

    ui::LayoutResourceMgr::instance()->loadVersion();

    {
        BasicProfiler::Scope profiler_scope("aoc");
        sead::Heap* heap = sead::ExpHeap::create(0, "aocManager", params.king_sys_heap, 8,
                                                 sead::Heap::cHeapDirection_Forward, false);
        aoc::Manager::createInstance(heap);
        aoc::Manager::instance()->init(heap);
        heap->adjust();
    }
}

}  // namespace ksys
