#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyFindBadStatusFriend : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyFindBadStatusFriend, ksys::act::ai::Ai)
public:
    explicit EnemyFindBadStatusFriend(const InitArg& arg);
    ~EnemyFindBadStatusFriend() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToStasisChild();

    // dynamic_param at offset 0x38
    ksys::act::BaseProcLink* mTargetActor_d{};
};
KSYS_CHECK_SIZE_NX150(EnemyFindBadStatusFriend, 0x40);

}  // namespace uking::ai
