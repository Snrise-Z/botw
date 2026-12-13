#include "KingSystem/XLink/xlinkPropertyTable.h"

#include "KingSystem/XLink/xlinkClusteredRendererPropertyTable.h"
#include "KingSystem/XLink/xlinkGlobalPropertyTable.h"

// The property table destructors are defined in this translation unit so that the empty
// PropertyTable destructor can be inlined into the derived classes' destructors.

namespace ksys::xlink {

PropertyTable::~PropertyTable() = default;

ClusteredRendererPropertyTable::~ClusteredRendererPropertyTable() = default;

GlobalPropertyTable::~GlobalPropertyTable() = default;

// The property table initializer is not decompiled yet, so reference the posture control enum's
// text table here to keep its text_ function emitted in this translation unit.
const char* getPostureControlEnumText(s32 idx) {
    return PostureControl::text(idx);
}

}  // namespace ksys::xlink
