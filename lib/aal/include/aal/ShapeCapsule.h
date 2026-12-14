#pragma once

#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A capsule-shaped sound shape. Only the members used by decompiled code are modelled;
/// the capsule-specific data lives after the base shape.
class ShapeCapsule : public Shape {
public:
    static ShapeCapsule* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);
};

}  // namespace aal
