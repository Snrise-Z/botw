#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class LynelStandBody : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(LynelStandBody, ksys::act::ai::Behavior)
public:
    explicit LynelStandBody(const InitArg& arg);
    ~LynelStandBody() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mStandRatioFB{};
    /* 0x30 */ const f32* mStandRatioLR{};
    /// Address of the AI tree variable, not the control unit itself.
    /* 0x38 */ void* mLynelBodyControlUnit{};
};
KSYS_CHECK_SIZE_NX150(LynelStandBody, 0x40);

}  // namespace uking::behavior
