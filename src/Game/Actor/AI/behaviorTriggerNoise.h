#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class TriggerNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(TriggerNoise, ksys::act::ai::Behavior)
public:
    explicit TriggerNoise(const InitArg& arg);

    void enter() override;
    void calc() override;

private:
    /* 0x28 */ u8 _28[0xe0];
};
KSYS_CHECK_SIZE_NX150(TriggerNoise, 0x108);

}  // namespace uking::behavior
