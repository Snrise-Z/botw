#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources that refer to an item @a actor can eat: items the actor can eat that
/// the player put down, that were dropped, or that are weapons.
class IsPlacedItemEatSearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    explicit IsPlacedItemEatSearchTargetFilter(ksys::act::Actor* actor) : mActor(actor) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor;
};
KSYS_CHECK_SIZE_NX150(IsPlacedItemEatSearchTargetFilter, 0x30);

}  // namespace uking::ai
