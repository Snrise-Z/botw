#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "aal/RollOffModel.h"

namespace sead {
class Heap;
}

namespace aal {

/// Reads the parameters of a roll-off curve from an XML document.
class RollOffCurveXmlReader {
public:
    RollOffCurveXmlReader(const sead::SafeStringBase<char>& file_name,
                          const sead::SafeStringBase<char>& label, sead::Heap* heap);
    virtual ~RollOffCurveXmlReader();

    bool isLoaded() const { return mLoaded; }

    // Only read parameters after a successful load; the culling distance has no default.
    f32 getRefDistance() const { return mRefDistance; }
    f32 getMaxDistance() const { return mMaxDistance; }
    f32 getRollOffFactor() const { return mRollOffFactor; }
    f32 getStartValue() const { return mStartValue; }
    bool isIncreaseMode() const { return mIncreaseMode; }
    f32 getCullingStartDistance() const { return mCullingStartDistance; }
    const RollOffModel& getRollOffModel() const { return mRollOffModel; }

private:
    bool loadSettingByXml_(const sead::SafeStringBase<char>& file_name,
                           const sead::SafeStringBase<char>& label, sead::Heap* heap);

    bool mLoaded;                // 0x08
    f32 mRefDistance;            // 0x0c
    f32 mMaxDistance;            // 0x10
    f32 mRollOffFactor;          // 0x14
    f32 mStartValue;             // 0x18
    bool mIncreaseMode;          // 0x1c
    f32 mCullingStartDistance;   // 0x20
    RollOffModel mRollOffModel;  // 0x24
};
static_assert(sizeof(RollOffCurveXmlReader) == 0x28, "aal::RollOffCurveXmlReader size mismatch");

}  // namespace aal
