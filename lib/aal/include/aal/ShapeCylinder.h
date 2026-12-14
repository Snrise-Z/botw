#pragma once

#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A cylindrical sound shape. Only the members used by decompiled code are modelled;
/// the cylinder-specific data lives after the base shape.
class ShapeCylinder : public Shape {
public:
    static ShapeCylinder* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);
};

}  // namespace aal
