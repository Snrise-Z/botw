#pragma once

#include <math/seadVector.h>
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::map {

/// Runtime state for an object that follows a rail: keeps track of the position, rotation and
/// progress along the rail that is currently being followed.
class RailMover {
public:
    RailMover();
    virtual ~RailMover() = default;

    /// Sets the rail to follow and the progress along it to start from.
    void setRail(Rail* rail, f32 progress);

    /// Sets whether the rail position is currently valid.
    /// The body (0x7100eebe9c) has not been decompiled yet; only its signature is known.
    void setIsValid(bool value);

    /// @return whether a rail is currently being followed.
    bool hasRail() const { return mCurrentRail != nullptr; }

    Rail* getRail() const { return mRail; }
    f32 getProgress() const { return mCurrentProgress; }
    /// @return the position along the rail.
    const sead::Vector3f& getPosition() const;

protected:
    // 0x08
    sead::Vector3f mPosition;
    // 0x14
    sead::Vector3f mRotation;
    // 0x20
    f32 mProgress;
    // 0x28
    Rail* mRail;
    // 0x30
    sead::Vector3f mCurrentPosition;
    // 0x3c
    sead::Vector3f mCurrentRotation;
    // 0x48
    f32 mCurrentProgress;
    // 0x50
    Rail* mCurrentRail;
    // 0x58
    bool mIsValid;
};
KSYS_CHECK_SIZE_NX150(RailMover, 0x60);

}  // namespace ksys::map
