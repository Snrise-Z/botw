#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GanonBeastFirstMessage : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GanonBeastFirstMessage, ksys::act::ai::Behavior)
public:
    explicit GanonBeastFirstMessage(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x90];
};
KSYS_CHECK_SIZE_NX150(GanonBeastFirstMessage, 0xb8);

}  // namespace uking::behavior
