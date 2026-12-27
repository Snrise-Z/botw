#pragma once

#include <math/seadMathCalcCommon.h>
#include "KingSystem/Map/mapRailMover.h"

namespace uking::ai {

/// Both AIs prepare the same movement data. Koroks only pass FrontDir on frame updates,
/// whereas BezierRailMove also passes it when entering a child action.
struct RailMoveTarget {
    const ksys::map::RailMover& mover;
    const sead::Vector3f* stop_pos = nullptr;
    sead::Vector3f front_dir = mover.calcFrontDir();

    const sead::Vector3f& getPosition() const {
        return stop_pos ? *stop_pos : mover.getCurrentPosition();
    }
};

enum class RailStopMode { Truncate, FollowBezierDirection };

inline void calcRailStopPos(const ksys::map::RailMover& mover, RailStopMode mode,
                            sead::Vector3f* pos) {
    auto* rail = mover.getRail();
    if (!rail) {
        *pos = mover.getPosition();
        return;
    }

    s32 index;
    if (mode == RailStopMode::FollowBezierDirection && rail->isBezier()) {
        if (mover.getDirection() < 0)
            index = sead::Mathf::ceil(mover.getProgress());
        else
            index = sead::Mathf::floor(mover.getProgress());
    } else {
        index = s32(mover.getProgress());
    }
    rail->calcTranslate(pos, index);
}

/// Only the Bezier child consumes the starting point of the approach (DynStartPos).
inline void calcRailStopApproach(const ksys::map::RailMover& mover, RailStopMode mode,
                                 sead::Vector3f* pos, sead::Vector3f* start = nullptr) {
    const auto& from = mover.getPosition();
    if (start)
        *start = from;
    calcRailStopPos(mover, mode, pos);
}

}  // namespace uking::ai
