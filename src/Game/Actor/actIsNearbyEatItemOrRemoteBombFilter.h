#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace uking::act {

/// Selects nearby items and remote bombs for the sandworm's vacuum attack.
class IsNearbyEatItemOrRemoteBombFilter : public ksys::act::AwarenessFilter {
public:
    IsNearbyEatItemOrRemoteBombFilter(const sead::Vector3f& center, f32 range)
        : mCenter(center), mRange(range) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;
    bool matchedRemoteBomb() const { return mMatchedRemoteBomb; }

private:
    sead::Vector3f mCenter;
    bool mMatchedRemoteBomb{};
    f32 mRange;
};
KSYS_CHECK_SIZE_NX150(IsNearbyEatItemOrRemoteBombFilter, 0x40);

}  // namespace uking::act
