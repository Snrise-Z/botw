#include "Game/Actor/Query/queryCheckPlayerState.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::query {

CheckPlayerState::CheckPlayerState(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPlayerState::~CheckPlayerState() = default;

// NON_MATCHING: only the tail merging of the switch cases differs. clang shares the accessor
// destructor/return block across a slightly different set of cases than the original did (it
// also folds case 0 and the early exits of case 22 into that block, and shares case 10 with
// case 11's round-bomb check) and schedules the boolean-to-int masking differently. All helper
// calls, branches and results are the same.
int CheckPlayerState::doQuery() {
    // Most states are a static check on the player actor, so the player is acquired into an
    // accessor and the corresponding PlayerBase helper is called with it.
    switch (*mPlayerState) {
    case 0: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isWearingNoUpperArmor(accessor);
    }
    case 1: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isRidingSandSeal(accessor);
    }
    case 2: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isSwimming(accessor);
    }
    case 3: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isRidingHorse(accessor);
    }
    case 4: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isGroundForEvent(accessor);
    }
    case 5: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isClimbingMaybe(accessor);
    }
    case 6: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isClingingToWallMaybe(accessor);
    }
    case 7: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isOnLadderMaybe(accessor);
    }
    case 8: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::runeMgrCheckCanUseStasis(accessor);
    }
    case 9: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::runeMgrCheckCanUseSquareBomb(accessor);
    }
    case 10: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::runeMgrCheckCanUseRoundBomb(accessor);
    }
    case 11: {
        bool can_use_square_bomb;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            act::PlayerInfo::getPlayerMaybe(&accessor);
            can_use_square_bomb = act::PlayerBase::runeMgrCheckCanUseSquareBomb(accessor);
        }

        if (can_use_square_bomb)
            return 1;

        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::runeMgrCheckCanUseRoundBomb(accessor);
    }
    case 12: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isInAirMaybe(accessor);
    }
    case 13: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isParagliderOut(accessor);
    }
    case 14: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isSquattingStillMaybe(accessor);
    }
    case 15: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isWaterDivingJumpActiveMaybe(accessor);
    }
    case 16:
        return ksys::snd::isPlayingBattleBgm();
    case 17: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isInWater(accessor);
    }
    case 18: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isWearingNoArmor(accessor);
    }
    case 19: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isOnRaft(accessor);
    }
    case 20: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isWaterFallActiveMaybe(accessor);
    }
    case 21: {
        bool is_large_damage;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            act::PlayerInfo::getPlayerMaybe(&accessor);
            is_large_damage = act::PlayerBase::isLargeDamageActive(accessor);
        }

        if (is_large_damage)
            return 1;

        auto* player = act::PlayerInfo::instance()->getPlayer_();
        if (!player)
            return 0;

        const sead::SafeString& as_name = player->getASList()->getCurrentASName(0, 0);
        return as_name.startsWith("Damage") || as_name == "DamageShock" ||
               as_name == "SlippingDown";
    }
    case 22: {
        ksys::act::ActorLinkConstDataAccess horse_accessor;
        ksys::act::acquireActor(&act::PlayerInfo::instance()->getHorseLink(), &horse_accessor);

        const uking::act::Rideable* rideable = horse_accessor.getRideable();
        if (!rideable)
            return 0;

        // Checks a flag bit of the registered horse's rideable that no decompiled code names yet.
        return (rideable->mFlags >> 2) & 1;
    }
    case 23: {
        auto* player = act::PlayerInfo::instance()->getPlayer_();
        if (!player)
            return 0;

        const sead::SafeString& as_name = player->getASList()->getCurrentASName(0, 0);
        return as_name == "CutFallLand";
    }
    case 24: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isShieldSurfing(accessor);
    }
    case 25: {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isOnIceMakerBlock(accessor);
    }
    case 26: {
        auto* player = act::PlayerInfo::instance()->getPlayer_();
        if (!player)
            return 0;

        auto* child = sead::DynamicCast<ksys::act::Actor>(player->getConnectedCalcChild());
        if (!child)
            return 0;

        return child->getName().findIndex("DgnObj_RemainsLithograghBall_AoC") != -1;
    }
    case 27: {
        auto* horse = act::PlayerInfo::instance()->getRiddenHorse();
        if (horse)
            return act::isActorOnGroundContact(horse, false);

        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isGroundForEvent(accessor);
    }
    case 28: {
        auto* horse = act::PlayerInfo::instance()->getRiddenHorse();
        if (horse)
            return act::isActorOnGroundContact(horse, true);

        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        return act::PlayerBase::isGroundForEvent(accessor);
    }
    default:
        return 0;
    }
}

void CheckPlayerState::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerState");
}

void CheckPlayerState::loadParams() {
    getDynamicParam(&mPlayerState, "PlayerState");
}

}  // namespace uking::query
