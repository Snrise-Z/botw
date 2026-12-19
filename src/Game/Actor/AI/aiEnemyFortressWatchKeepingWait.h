#pragma once

#include "Game/Actor/AI/aiEnemyFortressChatHelper.h"
#include "Game/Actor/AI/aiEnemyWatchKeepingWait.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyFortressWatchKeepingWait : public EnemyWatchKeepingWait {
    SEAD_RTTI_OVERRIDE(EnemyFortressWatchKeepingWait, EnemyWatchKeepingWait)
public:
    explicit EnemyFortressWatchKeepingWait(const InitArg& arg);
    ~EnemyFortressWatchKeepingWait() override;

    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // 0x80
    EnemyFortressChatHelper mChatHelper;
};
KSYS_CHECK_SIZE_NX150(EnemyFortressWatchKeepingWait, 0x450);

}  // namespace uking::ai
