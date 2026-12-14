#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources that refer to a dropped actor that @a actor can eat.
class IsDroppedEatSearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    explicit IsDroppedEatSearchTargetFilter(ksys::act::Actor* actor) : mActor(actor) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor;
};
KSYS_CHECK_SIZE_NX150(IsDroppedEatSearchTargetFilter, 0x30);

}  // namespace uking::ai
