#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "aal/FixedNamedObj.h"
#include "aal/ListenerDirectivity.h"

namespace aal {

class ListenerPoser;
class SpatialCalculator;
class UnifiablePosition;

/// The listener used for attenuation and panning. The camera can supply a separate view for angles.
class Listener : public FixedNamedObj<32>, public sead::hostio::Node {
    friend class Shape;
    friend class SpatialCalculator;
    friend class UnifiablePosition;

public:
    Listener();
    ~Listener() override;
    void setObjName(const sead::SafeStringBase<char>& name) override;

    void calc();
    void setPoser(ListenerPoser* poser);
    void calcLocalPosition(sead::Vector3f* out, const sead::Vector3f& pos) const;
    f32 calcLocalDistance(const sead::Vector3f& pos) const;
    void calcLocalPositionForAngle(sead::Vector3f* out, const sead::Vector3f& pos) const;
    void calcLocalMatrixForAngle(sead::Matrix34f* out, const sead::Matrix34f& matrix) const;

    f32 mVolume;                       // 0x58
    f32 mChannelVolume[3];             // 0x5c
    ListenerDirectivity mDirectivity;  // 0x68

private:
    bool mIgnoreDepth;            // 0xe8
    f32 mPlanarDistanceScale;     // 0xec
    bool mUseCameraForAngle;      // 0xf0
    ListenerPoser* mPoser;        // 0xf8
    sead::Matrix34f mViewMatrix;  // 0x100

public:
    /// The listener's world transform; its translation is the listener's position.
    sead::Matrix34f mMatrix;  // 0x130

private:
    sead::Matrix34f mCameraMatrix;   // 0x160
    sead::Vector3f mCameraPosition;  // 0x190
    sead::Vector3f mVelocity;        // 0x19c
    bool mResetVelocity;             // 0x1a8
    /// Zero derives velocity from the change in position each frame.
    u32 mVelocityMode;  // 0x1ac

public:
    sead::ListNode mListNode;  // 0x1b0
};

static_assert(sizeof(Listener) == 0x1c0, "aal::Listener size mismatch");

}  // namespace aal
