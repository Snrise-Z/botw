#pragma once

#include "Game/Actor/AI/aiEnemyFortressChatHelper.h"
#include "Game/Actor/AI/aiEnemyWaitViewItem.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

class EnemyFortressWait : public EnemyWaitViewItem {
    SEAD_RTTI_OVERRIDE(EnemyFortressWait, EnemyWaitViewItem)
public:
    explicit EnemyFortressWait(const InitArg& arg);
    ~EnemyFortressWait() override;

    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    void resetEatState() override;
    void applyEatRequest() override;
    void refreshEatState() override;

    // map_unit_param at offset 0x40
    const int* mFortressEatPer_m{};
    // map_unit_param at offset 0x48
    sead::SafeString mFortressEatItem_m{};
    // static_param at offset 0x58
    const int* mEatPer_s{};
    // static_param at offset 0x60
    sead::SafeString mEatItem_s{};
    // 0x70
    EnemyFortressChatHelper mChatHelper;
    // 0x440
    ksys::act::BaseProcHandle mProcHandle;
    // 0x450
    bool mEatRequested{};
    // 0x451
    bool mEatActive{};
};
KSYS_CHECK_SIZE_NX150(EnemyFortressWait, 0x458);

}  // namespace uking::ai
