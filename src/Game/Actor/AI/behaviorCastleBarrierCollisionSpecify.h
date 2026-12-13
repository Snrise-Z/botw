#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class CastleBarrierCollisionSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CastleBarrierCollisionSpecify, ksys::act::ai::Behavior)
public:
    explicit CastleBarrierCollisionSpecify(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void leave() override;

private:
    /* 0x28 */ u8 _28[0x20];
};
KSYS_CHECK_SIZE_NX150(CastleBarrierCollisionSpecify, 0x48);

}  // namespace uking::behavior
