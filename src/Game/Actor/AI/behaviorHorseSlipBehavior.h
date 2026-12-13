#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class HorseSlipBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseSlipBehavior, ksys::act::ai::Behavior)
public:
    explicit HorseSlipBehavior(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x78];
};
KSYS_CHECK_SIZE_NX150(HorseSlipBehavior, 0xa0);

}  // namespace uking::behavior
