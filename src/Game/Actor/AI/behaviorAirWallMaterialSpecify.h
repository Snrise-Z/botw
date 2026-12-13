#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class AirWallMaterialSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AirWallMaterialSpecify, ksys::act::ai::Behavior)
public:
    explicit AirWallMaterialSpecify(const InitArg& arg);

    void enter() override;

private:
    /* 0x28 */ u8 _28[0x30];
};
KSYS_CHECK_SIZE_NX150(AirWallMaterialSpecify, 0x58);

}  // namespace uking::behavior
