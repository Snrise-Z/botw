#pragma once

#include <prim/seadTypedBitFlag.h>
#include "Game/Actor/AI/aiGuardianAI.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GuardianRoot : public GuardianAI {
    SEAD_RTTI_OVERRIDE(GuardianRoot, GuardianAI)
public:
    /// Receiver for the messages addressed to the guardian. The messages are handled by
    /// handleMessage_, so the receiver itself does not consume any.
    class MessageReceiver : public uking::act::MessageReceiverLink {
    public:
        bool receive(const ksys::Message& message) override;
    };
    KSYS_CHECK_SIZE_NX150(MessageReceiver, 0x38);

    explicit GuardianRoot(const InitArg& arg);
    ~GuardianRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeToSoundReactionChild();
    void changeToSightReactionChild();

    enum class Request : u32 {
        Activate = 1 << 0,
        Suspend = 1 << 1,
    };

    // map_unit_param at offset 0x38
    const bool* mIsSuspended_m{};
    // aitree_variable at offset 0x40
    sead::Vector3f* mForceSetDropPos_a{};
    /* 0x48 */ sead::TypedBitFlag<Request> mRequests;
    /* 0x50 */ MessageReceiver mMessageReceiver;
};
KSYS_CHECK_SIZE_NX150(GuardianRoot, 0x88);

}  // namespace uking::ai
