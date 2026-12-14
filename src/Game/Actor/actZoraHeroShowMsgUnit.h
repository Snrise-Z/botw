#pragma once

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actHeroRelicBattleMessage.h"

namespace uking {

/// The "ZoraHeroShowMsgUnit" AI tree variable. It holds the message shown during the Zora hero
/// relic battle and is shared by every AI that participates in it.
class ZoraHeroShowMsgUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(ZoraHeroShowMsgUnit, AITreeVariableBase)
public:
    ~ZoraHeroShowMsgUnit() override = default;

    /* 0x08 */ act::HeroRelicBattleMessage mMessage;
};

}  // namespace uking
