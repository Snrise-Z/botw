#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GelDisableEyeControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GelDisableEyeControl, ksys::act::ai::Behavior)
public:
    explicit GelDisableEyeControl(const InitArg& arg);
    ~GelDisableEyeControl() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const bool* mIsImmediate{};
};
KSYS_CHECK_SIZE_NX150(GelDisableEyeControl, 0x30);

}  // namespace uking::behavior
