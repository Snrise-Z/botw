#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class CancelMessageSendToParts : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CancelMessageSendToParts, ksys::act::ai::Behavior)
public:
    explicit CancelMessageSendToParts(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x58];
};
KSYS_CHECK_SIZE_NX150(CancelMessageSendToParts, 0x80);

}  // namespace uking::behavior
