#pragma once

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "Game/Actor/System/actSpinLock.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class MessageTransceiverBase;
}

namespace uking::ai {

class GuardianMiniRoot : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(GuardianMiniRoot, EnemyRoot)
public:
    /// Sends the message (0x08000047) whose payload holds a value guarded by a spin lock; it is
    /// received by MessageReceiver8000047.
    class MessageSender : public uking::act::MessageSender {
    public:
        explicit MessageSender(ksys::MessageTransceiverBase* transceiver)
            : uking::act::MessageSender(transceiver, cMessageType) {}

        void* getUserData() override;

        struct Payload {
            /* 0x00 */ u32 value;
            /* 0x04 */ uking::act::SpinLock lock;
        };
        KSYS_CHECK_SIZE_NX150(Payload, 0x8);

    private:
        static constexpr u32 cMessageType = 0x08000047;
        /* 0x18 */ Payload mPayload{};
    };
    KSYS_CHECK_SIZE_NX150(MessageSender, 0x20);

    explicit GuardianMiniRoot(const InitArg& arg);
    ~GuardianMiniRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void updateSearchShaderAS();
    void updateDamageColorAS();

    // static_param at offset 0x1d8
    const float* mNeckRotRatio_s{};
    // static_param at offset 0x1e0
    const int* mJustGuardNumForBreak_s{};
    // static_param at offset 0x1e8
    const float* mRotStopSpeed_s{};
    // aitree_variable at offset 0x1f0
    int* mDamagedCount_a{};
    // aitree_variable at offset 0x1f8
    bool* mIsTransformedGuardianMini_a{};
    // aitree_variable at offset 0x200
    int* mGuardianMiniChanceTimeState_a{};
};

}  // namespace uking::ai
