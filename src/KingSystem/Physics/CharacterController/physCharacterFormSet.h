#pragma once

#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

class hkpShape;

namespace ksys::phys {

class Shape;

class CharacterFormSet {
    SEAD_RTTI_BASE(CharacterFormSet)
public:
    struct Form {
        hkpShape* havok_shape;  // 0x00
        Shape* shape;           // 0x08
        /// Whether the shape exposes a usable radius (capsule, prism or sphere).
        bool mHasRadius;  // 0x10
        /// Whether both of the shape's vertices are zero.
        bool mHasZeroVertices;  // 0x11
        /// Whether mVertexOffset was set up from the shape.
        bool mVertexOffsetValid;  // 0x12
        u8 _13;                   // 0x13
        /// Shape dimensions used when (re)building the Havok shape. mRadius is the radius
        /// exposed to the character controller when mHasRadius is set.
        f32 mRadius;                   // 0x14
        f32 mSize;                     // 0x18
        f32 mScale;                    // 0x1c
        sead::Vector3f mVertexOffset;  // 0x20
    };
    KSYS_CHECK_SIZE_NX150(Form, 0x30);

    explicit CharacterFormSet(f32 scale);
    virtual ~CharacterFormSet();

private:
    sead::Buffer<Form> mForms;  // 0x08
    f32 mScale;                 // 0x18
};
KSYS_CHECK_SIZE_NX150(CharacterFormSet, 0x20);

}  // namespace ksys::phys
