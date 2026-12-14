#pragma once

#include <basis/seadTypes.h>
#include <math/seadVectorFwd.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// The directivity of a listener: sounds in front of the listener are attenuated less than
/// sounds behind it.
class ListenerDirectivity {
public:
    struct Settings {
        f32 mInnerAngle;    // 0x00
        f32 mOuterAngle;    // 0x04
        f32 mNearDistance;  // 0x08
        f32 mFarDistance;   // 0x0c
        s32 _10;            // 0x10
        f32 _14;            // 0x14
    };

    ListenerDirectivity();
    ~ListenerDirectivity();

    void setParams(const Settings& params);

    /// Returns the directivity rate for @a position expressed in world space.
    f32 calcDistRate(const sead::Vector3f& position) const;
    /// Returns the directivity rate for @a position expressed relative to the listener.
    f32 calcDistRateLocal(const sead::Vector3f& position) const;

private:
    /* 0x00 */ u8 _0[0x80];
};
KSYS_CHECK_SIZE_NX150(ListenerDirectivity, 0x80);

}  // namespace aal
