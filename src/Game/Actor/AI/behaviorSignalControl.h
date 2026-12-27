#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SignalControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SignalControl, ksys::act::ai::Behavior)
public:
    explicit SignalControl(const InitArg& arg);
    ~SignalControl() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    const s32* mSignalType_s{};
    const bool* mIsOnOnEnter_s{};
    const bool* mIsReverseOnLeave_s{};
};
KSYS_CHECK_SIZE_NX150(SignalControl, 0x40);

}  // namespace uking::behavior
