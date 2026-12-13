#pragma once

#include "Game/Actor/System/actRegistedActorSet.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class RegistedActorSetActionBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RegistedActorSetActionBase, ksys::act::ai::Action)
public:
    explicit RegistedActorSetActionBase(const InitArg& arg);
    ~RegistedActorSetActionBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    /* 0x20 */ uking::act::RegistedActorSet mRegistedActorSet;
    // static_param at offset 0x400
    const bool* mTeachSelfRegistedActor_s{};
};
KSYS_CHECK_SIZE_NX150(RegistedActorSetActionBase, 0x408);

}  // namespace uking::action
