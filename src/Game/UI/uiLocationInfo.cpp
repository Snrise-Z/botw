#include "Game/UI/uiLocationInfo.h"

namespace uking::ui {

// NON_MATCHING: codegen only: the original's in-place re-initialisation leaves the list node
// alone, while sead::ListNode default-initialises its links, so this version clears the node too;
// the stores are also emitted in a different order (node first, then the vtable and the fields).
void LocationInfo::reset() {
    new (this) LocationInfo;
}

}  // namespace uking::ui
