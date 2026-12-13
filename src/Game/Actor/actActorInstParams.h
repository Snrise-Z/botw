#pragma once

#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Instance parameters used when spawning one of the Priest Boss's parts.
class ActorInstParams : public ksys::act::InstParamPack {
public:
    ~ActorInstParams() override = default;
};
KSYS_CHECK_SIZE_NX150(ActorInstParams, 0xd8);

}  // namespace uking::act
