#pragma once

#include "Game/Actor/AI/aiMessageReceiverOpenDoor.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Root AI of the treasure boxes of the "gamble" mini-game. The box can only be opened through
/// the "Open" attention action while the mini-game is running.
class GambleTreasureBoxRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GambleTreasureBoxRoot, ksys::act::ai::Ai)
public:
    explicit GambleTreasureBoxRoot(const InitArg& arg);
    ~GambleTreasureBoxRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

protected:
    // aitree_variable at offset 0x38
    bool* mIsOpenTreasureBox_a{};
    // aitree_variable at offset 0x40
    sead::SafeString* mDropActorName_a{};
    /* 0x48 */ MessageReceiverOpenDoor mReceiver;
};
KSYS_CHECK_SIZE_NX150(GambleTreasureBoxRoot, 0x88);

}  // namespace uking::ai
