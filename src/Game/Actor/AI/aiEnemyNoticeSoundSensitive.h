#pragma once

#include "Game/Actor/AI/aiEnemyNoticeSoundWithUI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeSoundSensitive : public EnemyNoticeSoundWithUI {
    SEAD_RTTI_OVERRIDE(EnemyNoticeSoundSensitive, EnemyNoticeSoundWithUI)
public:
    explicit EnemyNoticeSoundSensitive(const InitArg& arg);
    ~EnemyNoticeSoundSensitive() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Called once the enemy is allowed to notice a sound it has heard.
    virtual void onSoundDetected();

protected:
    // 0x60
    f32 mNoticeTimer{};
    // 0x64
    s32 mNoticeTimerMin{};
    // 0x68
    s32 mNoticeTimerMax{};
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeSoundSensitive, 0x70);

}  // namespace uking::ai
