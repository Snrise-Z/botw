#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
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

// 0x0000007100f3a4e4
bool isGameOver();
// 0x0000007100f3a4f0
void setIsGameOver(bool is_game_over);
// 0x0000007100f3a500
bool isGenStage();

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

// 0x0000007100f3a8d8
void preInitializeApp(const InitParams& params);

// 0x0000007100f3b1bc
bool checkPreInitializeResourcesStillLoading();

// 0x0000007100f3b240
void InitializeApp(const InitParams& params);

// 0x0000007100f40370
void setPlayerLink(act::PlayerLink* link);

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
