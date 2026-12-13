#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class PlayerMoveNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerMoveNoise, ksys::act::ai::Behavior)
public:
    explicit PlayerMoveNoise(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x20];
};
KSYS_CHECK_SIZE_NX150(PlayerMoveNoise, 0x48);

}  // namespace uking::behavior
