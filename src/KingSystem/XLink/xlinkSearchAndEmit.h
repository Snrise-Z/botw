#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {
class Actor;
}

namespace eft {
class Effect;
}

namespace ksys::xlink {

/// Searches the ELink and/or SLink asset `asset_key_name` on `actor` and emits it.
/// `type` selects which links to search: bit 0 for SLink, bit 1 for ELink.
/// If `effect` is non-null, the resulting handles are stored in it.
void xlinkSearchAndEmit(ksys::act::Actor* actor, const char* asset_key_name, s32 type,
                        eft::Effect* effect);

}  // namespace ksys::xlink
