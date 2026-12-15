#pragma once

#include "Game/Actor/Action/actionBasicSignalEnemyNotice.h"
#include "Game/Actor/actMessageSenderEnemyNotice.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Forces every actor linked to the actor to notice the player while the basic signal is on.
class BasicSignalEnemyForceNotice : public BasicSignalEnemyNotice {
    SEAD_RTTI_OVERRIDE(BasicSignalEnemyForceNotice, BasicSignalEnemyNotice)
public:
    explicit BasicSignalEnemyForceNotice(const InitArg& arg);
    ~BasicSignalEnemyForceNotice() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void onBasicSigOn() override;
    void calcBasicSigOn() override;

    /// Tells every actor linked to the actor the player's current position.
    void forceNoticePlayerToLinkedActors();

    // static_param at offset 0x20
    const int* mInterval_s{};
    // 0x28
    uking::act::MessageSenderEnemyNotice mSender;
    // 0x80
    f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(BasicSignalEnemyForceNotice, 0x88);

}  // namespace uking::action
