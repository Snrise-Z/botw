#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/System/Timer.h"

namespace uking::act {

/// State of the "hero relic battle" message that is shown to the player while riding the Zora
/// hero. It is shared between the AIs through the "ZoraHeroShowMsgUnit" AI tree variable.
class HeroRelicBattleMessage {
public:
    HeroRelicBattleMessage();

private:
    /// The kind of message that was requested; -1 when there is nothing to show.
    /* 0x000 */ s32 mRequest{-1};
    /* 0x004 */ u32 _004{};
    /// The 3D message balloon and its text (a Message3DText, not modelled yet).
    /* 0x008 */ u8 _008[0xd8];
    /// How long the message has been shown and how long it should stay visible.
    /* 0x0e0 */ ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    /* 0x0ec */ u8 _0ec[0x58];
};

/// Requests that the given message be shown. `type` selects the message to show; `force` shows
/// it even if the message state is currently busy.
void requestHeroRelicBattleMessage(HeroRelicBattleMessage* message, s32 type, bool force);

}  // namespace uking::act
