#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelUnit;

/// A helper that installs a procedurally driven render unit in place of the shapes of a ModelNW.
class ModelProceduralShape {
public:
    struct Arg;
    struct ResetArg;

    ModelProceduralShape();
    virtual ~ModelProceduralShape();

    /// Replaces the shape at @a shape_index of @a unit with a render unit that draws through this
    /// object's callbacks.
    void overrideShapeDraw(ModelUnit* unit, int shape_index, sead::Heap* heap);

private:
    sead::AnyDelegate1<const Arg&> mDrawDelegate;        // 0x08
    sead::AnyDelegate1<const ResetArg&> mResetDelegate;  // 0x28
};
KSYS_CHECK_SIZE_NX150(ModelProceduralShape, 0x48);

}  // namespace gsys
