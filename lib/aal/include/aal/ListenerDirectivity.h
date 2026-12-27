#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

#include "aal/Cone.h"

namespace aal {

/// Models the directivity of a listener: a cone of a given opening angle plus the distance
/// dependent rate that scales the sound depending on how far behind the listener a source is.
class ListenerDirectivity : public sead::hostio::Node {
    friend class Listener;

public:
    /// The raw parameters read from the attenuation resource. The cone angles are in degrees.
    struct Settings {
        f32 mInnerConeAngle;  // 0x00
        f32 mOuterConeAngle;  // 0x04
        f32 mInnerDistance;   // 0x08
        f32 mOuterDistance;   // 0x0c
        f32 mInnerRate;       // 0x10
        f32 mOuterRate;       // 0x14
    };

    ListenerDirectivity();
    virtual ~ListenerDirectivity();

    /// Applies @a settings and enables the directivity.
    void setParams(const Settings& settings);

    /// Returns the distance rate for @a position in world space.
    f32 calcDistRate(const sead::Vector3f& position) const;
    /// Returns the distance rate for @a position relative to the listener.
    f32 calcDistRateLocal(const sead::Vector3f& position) const;

private:
    /* 0x08 */ bool mEnabled;
    /* 0x10 */ Cone mCone;
    /* 0x60 */ f32 mInnerDistance;
    /* 0x64 */ f32 mOuterDistance;
    /* 0x68 */ f32 mDistanceRange;
    /* 0x6c */ f32 mInnerRate;
    /* 0x70 */ f32 mOuterRate;
    /* 0x74 */ f32 mRateRange;
    /// Set once the default parameters have been written; no decompiled reader yet.
    /* 0x78 */ bool mInitialized;
};
KSYS_CHECK_SIZE_NX150(ListenerDirectivity, 0x80);

}  // namespace aal
