#pragma once

#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

class Element;

/// Tag that links a chemical element to a physics rigid body.
class ElementUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(ElementUserTag, phys::UserTag)
public:
    ElementUserTag();
    ~ElementUserTag() override = default;

private:
    Element* mElement;  // 0x08
    void* _10;          // 0x10
};
KSYS_CHECK_SIZE_NX150(ElementUserTag, 0x18);

}  // namespace ksys::chm
