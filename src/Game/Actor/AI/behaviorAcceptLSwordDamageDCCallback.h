#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class AcceptLSwordDamageDCCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AcceptLSwordDamageDCCallback, ksys::act::ai::Behavior)
public:
    explicit AcceptLSwordDamageDCCallback(const InitArg& arg);

private:
    /* 0x28 */ u8 _28[0x30];
};
KSYS_CHECK_SIZE_NX150(AcceptLSwordDamageDCCallback, 0x58);

}  // namespace uking::behavior
