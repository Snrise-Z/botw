#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor is a Stalfos part that is close to a reference actor:
/// within a horizontal range of the reference position, within a height range of it, or within a
/// range of its home position.
class IsStalfosPartsInRangeFilter : public ksys::act::AwarenessFilter {
public:
    ~IsStalfosPartsInRangeFilter() override = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;

    /// Sets up the filter around @a actor, using @a range and @a home_range as the horizontal
    /// radii around the actor's position and home position, and @a height_range as the allowed
    /// height difference.
    void setup(ksys::act::Actor* actor, f32 range, f32 home_range, f32 height_range);

private:
    /* 0x28 */ f32 mRangeSq{};
    /* 0x2c */ f32 mHomeRangeSq{};
    /* 0x30 */ f32 mHeightRange{};
    /* 0x34 */ sead::Vector3f mCenter{};
    /* 0x40 */ sead::Vector3f mHomePos{};
};
KSYS_CHECK_SIZE_NX150(IsStalfosPartsInRangeFilter, 0x50);

}  // namespace uking::ai
