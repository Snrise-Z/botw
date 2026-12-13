#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetEnableResetToInitialState : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetEnableResetToInitialState, ksys::act::ai::Behavior)
public:
    explicit SetEnableResetToInitialState(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;

private:
    /* 0x28 */ u8 _28[0x18];
};
KSYS_CHECK_SIZE_NX150(SetEnableResetToInitialState, 0x40);

}  // namespace uking::behavior
