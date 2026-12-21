#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace sead {
class ArchiveRes;
class Framework;
class Heap;
class TaskBase;
}  // namespace sead

namespace ksys {
namespace act {
class PlayerLink;
}
namespace frm {
struct RootTaskParam;
}
}  // namespace ksys

namespace uking {
namespace ui {
class ScreenFactory;
}
class SystemPauseMgr;
}  // namespace uking

namespace ksys {

struct InitParams {
    sead::Heap* king_sys_heap;                  // 0x00
    sead::Heap* debug_heap;                     // 0x08
    sead::Framework* framework;                 // 0x10
    sead::TaskBase* root_task;                  // 0x18
    ksys::frm::RootTaskParam* root_task_param;  // 0x20
    uking::ui::ScreenFactory* screen_factory;   // 0x28
    u32 screen_factory_flags;                   // 0x30
    sead::SafeString app_def_path;              // 0x38
    uking::SystemPauseMgr* system_pause_mgr;    // 0x48
    u16 resource_heap_flags;                    // 0x50
};

/// The parameters used to load the bootup system archives.
struct SystemResourceLoadArg {
    sead::SafeString name;    // 0x00
    u64 _10;                  // 0x10
    sead::Heap* heap;         // 0x18
    u32 buffer_size;          // 0x20
    u32 load_data_alignment;  // 0x24
    u64 _28;                  // 0x28
    u64 _30;                  // 0x30
    u64 _38;                  // 0x38
    u64 _40;                  // 0x40
    u32 _48;                  // 0x48
    u8 _4c;                   // 0x4c
    u8 _4d[0x50 - 0x4d];      // 0x4d
    u64 _50;                  // 0x50
};

/// Loads one of the bootup system archives baked into the game's System directory.
// 0x0000007100f3a0c4
sead::ArchiveRes* loadSystemResource(const SystemResourceLoadArg& arg,
                                     const sead::SafeString& name);

// 0x0000007100f3a4e4
bool isGameOver();
// 0x0000007100f3a4f0
void setIsGameOver(bool is_game_over);
// 0x0000007100f3a500
bool isGenStage();
// 0x0000007100f3a50c
void setIsGenStage(bool is_gen_stage);

/// Whether the game is over.
extern __attribute__((visibility("hidden"))) bool sIsGameOver;
/// Whether the stage is being generated.
extern __attribute__((visibility("hidden"))) bool sIsGenStage;

/// Copies the initial game camera position into the global system state.
// 0x0000007100f3a4c0
void updateInitialCameraPosMaybe(const sead::Vector3f& pos);

/// Whether terrain loading is disabled, cached from the game configuration at boot.
/// The global is also read by the terrain and quest systems.
// TODO: move the definition (currently in frmRootTask.cpp) to its own translation unit, e.g.
// ksys.cpp, now that RootTask::prepare, one of its writers, is decompiled.
extern bool sTerrainLoadingDisabled;

/// Destroys the awareness and King Editor singletons.
// 0x0000007100f3d180
void deleteInstanceForNFPAwarenessAndKingEditor();

// 0x0000007100f3d304
s32 getSceneStatus();

/// Empty hook run once the framework's game scene has been initialized. The original body only
/// returns, so the name is inferred from its only call site, uking::frm::System::init.
// 0x0000007100f3d204
void initGameScene();

void initBaseProcMgr(sead::Heap* heap);

// 0x0000007100f39e08
void initGsysSystemTask(const InitParams& params);

// 0x0000007100f3a8d8
void preInitializeApp(const InitParams& params);

// 0x0000007100f3b1bc
bool checkPreInitializeResourcesStillLoading();

// 0x0000007100f3a82c
void createRegionLanguageMgr(sead::Heap* parent_heap);

/// Waits for the resources the stage needs to finish loading.
// 0x0000007100f3d1b4
void waitForResourceCreation1();

/// Runs the game scene's per-frame pre-calculation step. @a is_something comes from the game
/// scene and is forwarded to the overlay arena system.
// 0x0000007100f3d208
void gameScenePreCalc_(bool is_something);

// 0x0000007100f3b240
void InitializeApp(const InitParams& params);

// 0x0000007100f40370
void setPlayerLink(act::PlayerLink* link);

/// Used by CalcQuestAndEventAndActorDeleteOrPreload to tell whether the pending auto placement
/// invoker can run; it invokes the registered invoker and defaults to true when there is none.
// 0x7100edc580
bool invokeAutoPlacementInvoker();

/// Calculates the screens the quest/event step needs.
// 0x7100f3d5b0
void calcQuestAndEventScreens();

/// Calculates the event managers and processes the actors that are pending deletion.
// 0x7100f3d480
void calcEventManagersAndPreDelete();

/// Sets up the terrain-related systems for the current scene.
// 0x7100f3d314
void initSomeTerrainStuff();

/// Reports that the emergency heap was used through a play report.
// 0x0000007100fd266c
void reportEmergencyHeapUse(sead::Heap* heap);

// Frame calculation steps.
// 0x0000007100f3d8c4
void CalcMessageDispatcher();
// 0x0000007100f3ed50
void CalcWorldMgrPre();
// 0x0000007100f3d534
void CalcQuestAndEventAndActorDeleteOrPreload();
// 0x0000007100f3d7e4
void CalcWorldMgr();
// 0x0000007100f3ed98
void CalcPlacementMgr();
// 0x0000007100f3db0c
void CalcPlayReportAndStatsMgr();
// 0x0000007100f3f018
void CalcAttentionAndVibration();
// 0x0000007100f3d864
void CalcParticleAndBaseProcMgr();
// 0x0000007100f3f070
void CalcView1();
// 0x0000007100f3eeac
void CalcControllerAndUi();

}  // namespace ksys
