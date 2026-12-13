#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The actor that owns the data of a cooked dish.
class CookResult : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(CookResult, ksys::act::Actor)

public:
    /// Replaces the cooked item data with @a item.
    void setCookItem(void* item);
};

}  // namespace uking::act
