#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "aal/NamedObj.h"

namespace aal {

class ShapeParam;

/// A registered template that shapes can be created from.
class ShapeTemplate : public NamedObj {
private:
    // FixedNamedObj<32> and its fixed string are not modelled in full yet.
    u8 _18[0x38];  // 0x18

public:
    ShapeTemplate();
    virtual ~ShapeTemplate();

    void initialize(const sead::SafeStringBase<char>& name, const ShapeParam& param);

    sead::ListNode mListNode;  // 0x50

private:
    u32 mType;             // 0x60
    sead::Vector3f mVec1;  // 0x64
    sead::Vector3f mVec2;  // 0x70
    sead::Vector3f mVec3;  // 0x7c
    u32 mFlags;            // 0x88
    u16 _8c;               // 0x8c
    u8 _8e;                // 0x8e
};

static_assert(sizeof(ShapeTemplate) == 0x90, "aal::ShapeTemplate size mismatch");

}  // namespace aal
