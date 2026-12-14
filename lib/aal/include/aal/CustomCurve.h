#pragma once

#include <container/seadOffsetList.h>

#include "aal/Curve.h"
#include "aal/CustomCurveSegment.h"

namespace aal {

class CustomCurveXmlWriter;

/// Curve made up of explicitly authored control points loaded from a resource or XML document.
class CustomCurve : public Curve {
    SEAD_RTTI_OVERRIDE(CustomCurve, Curve)
private:
    friend class CustomCurveXmlWriter;

    sead::OffsetList<CustomCurveSegment> mSegments;  // 0x68
};

}  // namespace aal
