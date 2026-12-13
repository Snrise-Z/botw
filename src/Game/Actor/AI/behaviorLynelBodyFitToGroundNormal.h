#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class LynelBodyFitToGroundNormal : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(LynelBodyFitToGroundNormal, ksys::act::ai::Behavior)
public:
    explicit LynelBodyFitToGroundNormal(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x10];
};
KSYS_CHECK_SIZE_NX150(LynelBodyFitToGroundNormal, 0x38);

}  // namespace uking::behavior
