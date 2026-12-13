#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SignalControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SignalControl, ksys::act::ai::Behavior)
public:
    explicit SignalControl(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x18];
};
KSYS_CHECK_SIZE_NX150(SignalControl, 0x40);

}  // namespace uking::behavior
