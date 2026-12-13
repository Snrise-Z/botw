#pragma once

#include "Game/Actor/Action/actionMessageReceiverRopeCut.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class Bolt : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(Bolt, ksys::act::ai::Action)
public:
    explicit Bolt(const InitArg& arg);
    ~Bolt() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // map_unit_param at offset 0x20
    const bool* mIsNoBindAlive_m{};
    // offset 0x28
    ksys::act::BaseProcLink mBindActor;
    // offset 0x38
    MessageReceiverRopeCut mRopeCutReceiver;
};

}  // namespace uking::action
