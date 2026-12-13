#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class InWaterNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(InWaterNoise, ksys::act::ai::Behavior)
public:
    explicit InWaterNoise(const InitArg& arg);

    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0xd8];
};
KSYS_CHECK_SIZE_NX150(InWaterNoise, 0x100);

}  // namespace uking::behavior
