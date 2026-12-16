#include "Game/Actor/AI/behaviorGiantGuardWeakPoint.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actGiantPartBoneUnit.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

// NON_MATCHING: only codegen differs. The original holds the owning actor and the newly created
// GiantPartBoneUnit in two callee-saved registers in the opposite order from this build, and it
// schedules two independent vtable-table loads in a different order. All values and the control
// flow are identical.
bool getOrCreateGiantPartBoneUnit(void** out, sead::Heap* heap, void* cell,
                                  ksys::act::Actor* actor) {
    *out = nullptr;
    if (!cell)
        return false;

    auto** unit_cell = static_cast<GiantPartBoneUnit**>(cell);
    auto* unit = *unit_cell;

    if (!unit) {
        unit = new (heap) GiantPartBoneUnit(actor);
        if (!unit)
            return false;

        unit->mRefCount = 1;
        *unit_cell = unit;
    } else {
        if (!sead::IsDerivedFrom<GiantPartBoneUnit>(unit))
            return false;

        ++unit->mRefCount;
    }

    *out = cell;
    return true;
}

}  // namespace uking::behavior
