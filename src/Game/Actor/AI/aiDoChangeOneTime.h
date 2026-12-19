#pragma once

#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class DoChangeOneTime : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DoChangeOneTime, ksys::act::ai::Ai)
public:
    explicit DoChangeOneTime(const InitArg& arg);
    ~DoChangeOneTime() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Forgets the attention message payload the binder copied.
    void clearAttentionState() {
        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        // The original routes this call through the vtable, so call it through a pointer.
        (&mAttentionBinder)->resetPayload();
    }

    /* 0x38 */ uking::act::AttentionBinder mAttentionBinder;
};
KSYS_CHECK_SIZE_NX150(DoChangeOneTime, 0x78);

}  // namespace uking::ai
