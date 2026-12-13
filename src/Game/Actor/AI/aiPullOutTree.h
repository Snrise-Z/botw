#pragma once

#include "Game/Actor/AI/aiMessageReceiverPullOutTreeReady.h"
#include "Game/Actor/AI/aiMessageSenderPullOutTreeRequest.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PullOutTree : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PullOutTree, ksys::act::ai::Ai)
public:
    explicit PullOutTree(const InitArg& arg);
    ~PullOutTree() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    void changeToRotateChild();
    void changeToMove();
    void changeToEquipChild();
    void changeToSpawnWaitChild();

    /// Writes the world position of the target actor into @a pos.
    void getTargetActorPos(sead::Vector3f& pos);

    // static_param at offset 0x38
    const float* mTurnAng_s{};
    // dynamic_param at offset 0x40
    ksys::act::BaseProcLink* mTargetActor_d{};

    /* 0x48 */ MessageSenderPullOutTreeRequest mSender;
    /* 0x78 */ MessageReceiverPullOutTreeReady mReceiver;
};
KSYS_CHECK_SIZE_NX150(PullOutTree, 0xb0);

}  // namespace uking::ai
