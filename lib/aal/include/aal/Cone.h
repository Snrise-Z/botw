#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace aal {

/// A cone whose central axis follows an actor's matrix, used to attenuate sound sources
/// depending on their position relative to the actor.
class Cone {
public:
    Cone();
    virtual ~Cone();

    /// Copies the actor matrix and derives the cone's central axis from it.
    void setActorMatrix(const sead::Matrix34f& matrix);

    /// Writes the cone's origin (the translation part of the actor matrix) to @a position.
    void getPosition(sead::Vector3f* position) const;

    /// Sets the inner and outer opening angles of the cone.
    void setAngle(f32 inner_angle, f32 outer_angle);

    /// Returns the angle between the cone's central axis and @a position.
    f32 calcAngle(const sead::Vector3f& position) const;

    /// Returns how far @a position is between the inner and outer angles (0 to 1).
    f32 calcRate(const sead::Vector3f& position) const;

    /// Same as calcRate() but the position is measured relative to the cone's origin.
    f32 calcRateOriginShiftPos(const sead::Vector3f& position) const;

    /* 0x08 */ sead::Matrix34f mMatrix;
    /* 0x38 */ sead::Vector3f mAxis;
    /* 0x44 */ f32 mInnerAngle;
    /* 0x48 */ f32 mOuterAngle;
    /* 0x4c */ f32 mAngleRange;
    /* 0x50 */ sead::ListNode mListNode;
};
static_assert(sizeof(Cone) == 0x60, "aal::Cone size mismatch");
static_assert(offsetof(Cone, mListNode) == 0x50, "aal::Cone::mListNode offset mismatch");

}  // namespace aal
