#pragma once

#include "Game/Actor/AI/aiMessageReceiverGrab.h"
#include "Game/Actor/AI/aiMessageReceiverLifted.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleLiftableDLC : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleLiftableDLC, ksys::act::ai::Ai)
public:
    explicit SimpleLiftableDLC(const InitArg& arg);
    ~SimpleLiftableDLC() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Puts the actor into the child state that matches whether and how it is being carried.
    void changeToCarryStateChild();
    /// Enables or disables the "Grab" attention client depending on the actor's scale.
    void updateGrabAttClient();

    // static_param at offset 0x38
    const float* mScaleToLiftUp_s{};
    // 0x40
    uking::ai::MessageReceiverGrab mGrabReceiver;
    // 0x80
    uking::ai::MessageReceiverLifted mLiftedReceiver;
    // 0xc8
    u32 _c8{};
    // 0xcc
    u8 _cc[4];
    // 0xd0
    bool mGrabAttClientEnabled{};
    // 0xd1
    bool mIsGrabAttClientDebugEnabled{};
};
KSYS_CHECK_SIZE_NX150(SimpleLiftableDLC, 0xd8);

}  // namespace uking::ai
