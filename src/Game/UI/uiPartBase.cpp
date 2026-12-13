#include "Game/UI/uiPartBase.h"

namespace uking::ui {

PartBase::PartBase() = default;

// NON_MATCHING: the inlined base destructor emits the secondary vtable stores in a different
// order; destruction order and effects are identical.
PartBase::~PartBase() = default;

}  // namespace uking::ui
