#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "aal/SpatialCalculator.h"

namespace aal {

class Shape;

/// Spatial properties (positioning, attenuation, ...) of a sound source or emitter.
class SpatialSetting {
public:
    SpatialSetting();
    virtual ~SpatialSetting();

    void reset();
    void setPositioned(bool enabled);
    void setPositionFollow(bool enabled);
    void setSpatialCalculatorSetting(const SpatialCalculator::Setting& setting);
    void setShape(Shape* shape);

    bool isPositioned() const { return mPositioned; }
    bool isPositionFollow() const { return mPositionFollow; }
    bool isUnified() const { return mSpatialCalculatorSetting.isUnified(); }
    const SpatialCalculator::Setting& getSpatialCalculatorSetting() const {
        return mSpatialCalculatorSetting;
    }

private:
    friend class SoundSource;

    u8 _08[0x3c];                                          // 0x08
    bool mPositioned;                                      // 0x44
    bool mPositionFollow;                                  // 0x45
    bool mForceNew;                                        // 0x46
    u8 _47;                                                // 0x47
    SpatialCalculator::Setting mSpatialCalculatorSetting;  // 0x48
};
KSYS_CHECK_SIZE_NX150(SpatialSetting, 0x80);

}  // namespace aal
