#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace ksys {
namespace act {
class PlayerLink;
}

struct InitParams {
    sead::Heap* king_sys_heap;
};

// 0x0000007100f3a4e4
bool isGameOver();
// 0x0000007100f3a4f0
void setIsGameOver(bool is_game_over);

// 0x0000007100f3d304
s32 getSceneStatus();

void initBaseProcMgr(sead::Heap* heap);

// 0x0000007100f3d304
s32 getSceneStatus();

// 0x0000007100f3a8d8
void preInitializeApp(const InitParams& params);

// 0x0000007100f40370
void setPlayerLink(act::PlayerLink* link);

// Frame calculation steps.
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

}  // namespace ksys
