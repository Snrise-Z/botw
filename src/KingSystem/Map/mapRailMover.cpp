#include "KingSystem/Map/mapRailMover.h"

namespace ksys::map {

// NON_MATCHING: the original interleaves the zero stores in a different order (same fields are
// zeroed and the same values are stored).
RailMover::RailMover() {
    mPosition.set(0, 0, 0);
    mRotation.set(0, 0, 0);
    mProgress = 0.0;
    mRail = nullptr;
    mCurrentPosition.set(0, 0, 0);
    mCurrentRotation.set(0, 0, 0);
    mCurrentProgress = 0.0;
    mCurrentRail = nullptr;
    mIsValid = true;
}

const sead::Vector3f& RailMover::getPosition() const {
    return mPosition;
}

}  // namespace ksys::map
