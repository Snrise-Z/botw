#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::world {

/// A box-shaped wind region that can push actors around.
class ElementWindBox : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementWindBox, chm::Element)
public:
    ~ElementWindBox() override;
};

}  // namespace ksys::world
