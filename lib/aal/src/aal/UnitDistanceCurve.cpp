#include "aal/UnitDistanceCurve.h"

namespace aal {

// Reference the enum's text table here to keep its text_ function emitted in this translation unit.
const char* getUnitDistanceCurveTypeEnumText(s32 idx) {
    return UnitDistanceCurve::CurveType::text(idx);
}

}  // namespace aal
