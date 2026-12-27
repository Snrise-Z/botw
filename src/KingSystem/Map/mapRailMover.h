#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::map {

/// Looks up a linked rail without reporting an error if the actor has none.
/// The index overload assumes a valid slot in the placement's null-terminated link array.
Rail* findLinkedRail(const act::Actor* actor, s32 index);
Rail* findLinkedRail(const act::Actor* actor, const sead::SafeString& name);

/// Runtime state for an object that follows a rail.
class RailMover {
public:
    RailMover();
    virtual ~RailMover() = default;

    enum AdvanceFlag : u32 {
        ReachedPoint = 1 << 0,
        ReachedEnd = 1 << 1,
    };

    virtual void reset();
    /// Tests the destination rail, which must be present for nonzero progress.
    virtual bool isAtEnd() const;
    /// Negative distance advances to the next point rather than by a fixed distance.
    /// The plain mover needs a nonpositive NextDistance at an open end unless the caller
    /// turns back or changes rails before advancing past it. Otherwise a full step at the
    /// last point can return its entire distance to the loop.
    virtual void advance(f32 distance, const sead::Vector3f* direction, sead::BitFlag32* flags);
    void advance(f32 distance) { advance(distance, nullptr, nullptr); }

    /// A non-null rail must already have its points populated.
    void setRail(Rail* rail, f32 progress);
    void copyState(const RailMover& other);
    void setDirection(s32 direction);
    s32 getDirection() const { return mDirection; }
    static f32 getMinAdvanceDistance();
    void getStartTangent(sead::Vector3f* tangent) const;
    void getCurrentTangent(sead::Vector3f* tangent) const;

    /// Tests the destination, which can be on a different rail after crossing a junction.
    bool hasRail() const;
    /// Requires a start rail. Use getRail() rather than hasRail() to check for one.
    bool isClosed() const;
    Rail* getRail() const { return mState.rail; }
    f32 getStartProgress() const { return mState.progress; }
    f32 getProgress() const { return mCurrentState.progress; }
    const sead::Vector3f& getPosition() const { return mState.getPosition(); }
    const sead::Vector3f& getCurrentPosition() const { return mCurrentState.getPosition(); }

    /// The rail move actions use the direction from the target back to the start as FrontDir.
    sead::Vector3f calcFrontDir() const {
        sead::Vector3f dir = getPosition();
        dir -= getCurrentPosition();
        dir.normalize();
        return dir;
    }

protected:
    /// The two positions tracked by the mover can be on different rails at a junction.
    struct RailState {
        RailState() = default;
        RailState(const RailState& other);
        void reset() {
            progress = 0.0f;
            rail = nullptr;
            position = sead::Vector3f::zero;
            tangent = sead::Vector3f::zero;
        }
        void copyFrom(const RailState& other);
        const sead::Vector3f& getPosition() const;
        RailConnectable* getConnectableRail() const;
        void getAdjacentPoints(const RailPoint** previous, const RailPoint** next) const;
        void setProgress(f32 value) {
            if (!rail)
                return;
            progress = value;
            clampProgress();
            rail->calcTranslateRotate(&position, &tangent, progress);
        }
        void clampProgress();
        /// Advances at most one segment and returns the unconsumed distance.
        f32 advanceSegment(f32 distance, s32 direction, sead::BitFlag32* flags, bool mark_end);

        sead::Vector3f position{0, 0, 0};
        sead::Vector3f tangent{0, 0, 0};
        f32 progress = 0.0f;
        Rail* rail = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(RailState, 0x28);

    RailState mState;
    RailState mCurrentState;
    s8 mDirection = 1;
};
KSYS_CHECK_SIZE_NX150(RailMover, 0x60);

}  // namespace ksys::map
