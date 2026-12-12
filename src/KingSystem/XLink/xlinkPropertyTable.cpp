#include "KingSystem/XLink/xlinkPropertyTable.h"

#include "KingSystem/XLink/xlinkClusteredRendererPropertyTable.h"
#include "KingSystem/XLink/xlinkGlobalPropertyTable.h"

// The property table destructors are defined in this translation unit so that the empty
// PropertyTable destructor can be inlined into the derived classes' destructors.

namespace ksys::xlink {

PropertyTable::~PropertyTable() = default;

ClusteredRendererPropertyTable::~ClusteredRendererPropertyTable() = default;

GlobalPropertyTable::~GlobalPropertyTable() = default;

}  // namespace ksys::xlink
