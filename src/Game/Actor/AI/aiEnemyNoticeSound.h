#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeSound, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeSound(const InitArg& arg);
    ~EnemyNoticeSound() override;

    bool isFinished() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    virtual void changeToNotice();
    virtual void updateLookAt();

protected:
    void changeToNoticeChildMaybe();
    void changeToActionChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // 0x40
    f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeSound, 0x48);

}  // namespace uking::ai
