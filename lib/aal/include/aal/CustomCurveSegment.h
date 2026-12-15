#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>

#include "KingSystem/Utils/Types.h"
#include "aal/CustomCurveType.h"

namespace aal {

/// One control point of a custom curve.
class CustomCurveSegment {
public:
    f32 mPos = 0.0f;                                  // 0x00
    f32 mValue = 1.0f;                                // 0x04
    CustomCurveType mType = CustomCurveType::Linear;  // 0x08
    f32 mCoef = 1.0f;                                 // 0x0c
    sead::ListNode mListNode;                         // 0x10
};
KSYS_CHECK_SIZE_NX150(CustomCurveSegment, 0x20);

}  // namespace aal
