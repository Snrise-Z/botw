#include "gsys/gsysG3dResShapeEx.h"

// gsys::G3dResShapeEx's destructor lives in a translation unit that has not been decompiled yet, so
// nothing references the destructor of the shape's assign-info array. Construct and destroy an
// instance to force the array's special members to be emitted. This function intentionally has
// external linkage so that the compiler cannot discard it.
void forceAssignInfoArrayInstantiation() {
    [[maybe_unused]] sead::UnsafeArray<gsys::G3dResShapeEx::AssignInfo, 60> assignInfos;
}
