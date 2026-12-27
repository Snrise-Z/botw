#pragma once

#include <math/seadVector.h>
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

    Element* getElement() const { return mElement; }

private:
    Element* mElement = nullptr;  // 0x08
    sead::Vector3f mPosition;     // 0x10
    f32 mRadius = 1.0f;           // 0x1c
};
KSYS_CHECK_SIZE_NX150(ElementUserTag, 0x20);

}  // namespace ksys::chm
