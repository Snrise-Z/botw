#pragma once

#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

class Element;

/// A single instance of a chemical element as simulated by the chemical world. The world creates
/// one instance per emitted element; later versions of this header will name the remaining fields
/// once the rest of the element simulation is decompiled.
class ElementInstance {
public:
    virtual ~ElementInstance();

    /// The configuration of the element, copied from the "chmres" resource.
    // 0x08
    const SystemConfig::Element* mConfig = nullptr;
    /// The element this instance was created for.
    // 0x10
    Element* mElement = nullptr;
    /// Instance state flags; the element simulation sets bits 6 and 10 when the instance is
    /// initialised and bit 4 from Element::markInstance.
    // 0x18
    u16 mFlags = 0;
    /// Non-zero once the element simulation considers the instance active.
    // 0x1a
    bool mIsActive = false;
    u8 _1b = 0;
    // 0x1c
    u8 _1c[0x84];
};
KSYS_CHECK_SIZE_NX150(ElementInstance, 0xa0);

}  // namespace ksys::chm
