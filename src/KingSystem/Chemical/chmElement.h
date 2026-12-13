#pragma once

#include "KingSystem/Chemical/chmElementBase.h"
#include "KingSystem/Chemical/chmElementName.h"
#include "KingSystem/Chemical/chmElementUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

class World;

/// A chemical element that can be spawned in the world. The element owns a sub-heap and a
/// physics user tag, and is registered in the chemical element manager.
class Element : public ElementBase {
    SEAD_RTTI_OVERRIDE(Element, ElementBase)
public:
    Element(const ElementName& name, sead::Heap* heap, bool flag);
    ~Element() override;

    /// Registers the element with the chemical world.
    void emitWrap(const ElementName& name, World* world);

private:
    void* _10;                // 0x10
    u16 mFlags;               // 0x18
    u16 _1a;                  // 0x1a
    void* _20;                // 0x20
    ElementUserTag mUserTag;  // 0x28
    u32 _40;                  // 0x40
    f32 _44;                  // 0x44
};
KSYS_CHECK_SIZE_NX150(Element, 0x48);

}  // namespace ksys::chm
