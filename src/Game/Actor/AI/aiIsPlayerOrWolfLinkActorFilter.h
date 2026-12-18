#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor is the player or Wolf Link.
class IsPlayerOrWolfLinkActorFilter : public ksys::act::AwarenessFilter {
public:
    /// Looks up whether @a actor is tagged as the player or as Wolf Link.
    explicit IsPlayerOrWolfLinkActorFilter(ksys::act::Actor* actor);
    ~IsPlayerOrWolfLinkActorFilter() override;

    bool isMatch(ksys::act::AwarenessSource* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor{};
    /* 0x30 */ bool mIsPlayer{};
    /* 0x31 */ bool mIsWolfLink{};
};
KSYS_CHECK_SIZE_NX150(IsPlayerOrWolfLinkActorFilter, 0x38);

}  // namespace uking::ai
