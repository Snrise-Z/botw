#pragma once

#include "Game/Actor/Action/actionMessageSenderTeachPlayerInArea.h"
#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Teaches the player about an area when they enter it, by messaging the ref actors.
class TeachPlayerInAreaForRefActor : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TeachPlayerInAreaForRefActor, ksys::act::ai::Action)
public:
    explicit TeachPlayerInAreaForRefActor(const InitArg& arg);
    ~TeachPlayerInAreaForRefActor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void sendAreaMessageToRefActor();

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mNextTimer_s{};
    // 0x28: whether the player was inside the area the last time it was checked.
    bool mIsInArea{};
    // 0x30
    uking::ActorTimer mTimer;
    // 0x48
    MessageSenderTeachPlayerInArea mMessageSender;
};
KSYS_CHECK_SIZE_NX150(TeachPlayerInAreaForRefActor, 0x78);

}  // namespace uking::action
