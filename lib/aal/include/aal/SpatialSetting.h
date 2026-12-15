#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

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
    void setActorMatrix(const sead::Matrix34f& matrix);
    void setVelocity(const sead::Vector3f& velocity);
    void setActorPositioning(const sead::Vector3f& position, const sead::Vector3f& rotation);
    void getPosition(sead::Vector3f* position) const;
    void setAttenuator(const sead::SafeStringBase<char>& name);
    void setDopplerFactor(f32 factor);
    void setSoundSourceSize(f32 size);
    void setUseSoundSourceSizeForAttenuation(bool enabled);
    void setRotatingStereoEnabled(bool enabled);
    void setListenerDirectivityEnabled(bool enabled);
    void setUnified(bool enabled);
    void setUserParam(u64 param);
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
    friend class SoundSourceUnifierSource;

    sead::Matrix34f mActorMatrix;                          // 0x08
    sead::Vector3f mVelocity;                              // 0x38
    bool mPositioned;                                      // 0x44
    bool mPositionFollow;                                  // 0x45
    bool mForceNew;                                        // 0x46
    u8 _47;                                                // 0x47
    SpatialCalculator::Setting mSpatialCalculatorSetting;  // 0x48
};
KSYS_CHECK_SIZE_NX150(SpatialSetting, 0x80);

}  // namespace aal
