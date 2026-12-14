#pragma once

#include "Game/Actor/AI/aiMessageReceiverOpenDoor.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeyLockedShutter : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KeyLockedShutter, ksys::act::ai::Ai)
public:
    explicit KeyLockedShutter(const InitArg& arg);
    ~KeyLockedShutter() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /* 0x38 */ MessageReceiverOpenDoor mReceiver;
};
KSYS_CHECK_SIZE_NX150(KeyLockedShutter, 0x78);

}  // namespace uking::ai
