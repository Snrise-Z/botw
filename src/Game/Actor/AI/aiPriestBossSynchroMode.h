#pragma once

#include "Game/Actor/AI/aiPriestBoss.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Returns the name of the AI child that runs the synchro mode state @a state (0 to 5); the names
/// are the synchro attack states of the Priest Boss (circle formation bow/rush, single line
/// meteor/rush, wait and end).
/// The body (0x71005309b0) has not been decompiled yet; only its signature is known.
const char* PriestBossSynchroModeState_text(s32 state);

class PriestBossSynchroMode : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossSynchroMode, PriestBoss)
public:
    explicit PriestBossSynchroMode(const InitArg& arg);
    ~PriestBossSynchroMode() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // aitree_variable at offset 0x40
    int* mEquipWeaponBufIndex_a{};
    // aitree_variable at offset 0x48
    bool* mReturnFromBananaMode_a{};
    // 0x50: the synchro mode state the AI is currently running (see
    // PriestBossSynchroModeState_text).
    s32 mState{};
};
KSYS_CHECK_SIZE_NX150(PriestBossSynchroMode, 0x58);

}  // namespace uking::ai
