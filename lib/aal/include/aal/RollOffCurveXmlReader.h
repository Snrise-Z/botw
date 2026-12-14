#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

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

private:
    bool loadSettingByXml_(const sead::SafeStringBase<char>& file_name,
                           const sead::SafeStringBase<char>& label, sead::Heap* heap);

    bool mLoaded;               // 0x08
    f32 mRefDistance;           // 0x0c
    f32 mMaxDistance;           // 0x10
    f32 mRollOffFactor;         // 0x14
    f32 mStartValue;            // 0x18
    bool mIncreaseMode;         // 0x1c
    u32 _20;                    // 0x20
    f32 mCullingStartDistance;  // 0x24
};

}  // namespace aal
