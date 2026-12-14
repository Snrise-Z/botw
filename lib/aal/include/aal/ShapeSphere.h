#pragma once

#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A spherical sound shape. Only the members used by decompiled code are modelled;
/// the sphere-specific data lives after the base shape.
class ShapeSphere : public Shape {
public:
    static ShapeSphere* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);
};

}  // namespace aal
