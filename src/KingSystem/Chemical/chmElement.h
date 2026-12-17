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

    virtual void m2() override;
    virtual void m3() override;
    virtual void m4() override;
    virtual void m5() override;
    virtual void m6() override;
    virtual void m7() override;
    virtual void m8() override;
    /// Whether the element is updated even while the chemical world defers normal element updates;
    /// an element whose dynamic flag is set also gets its update mode selected differently. The
    /// original returns true when the element has been emitted and the emitted object's field at
    /// offset 0x78 is 1.
    virtual bool isDynamicElement() override;
    virtual void m10() override;
    /// Updates the debug colour of the element's rigid body from the per-element-type debug colour
    /// tables.
    virtual void updateDebugColor() override;
    virtual void m12() override;
    virtual void m13() override;
    virtual void m14() override;
    virtual void m15() override;
    virtual void m16() override;
    virtual void m17() override;
    /// Whether the element contributes a wind effect to the chemical objects it overlaps.
    /// The original returns false; wind elements override it.
    virtual bool hasWindInfluence() override;
    virtual void m19() override;
    virtual void m20() override;
    virtual void m21() override;
    virtual void m22() override;
    virtual void m23() override;
    virtual void m24() override;
    virtual void m25() override;
    /// Returns the element's power level: 1 for the default level and 2 for stronger elements.
    virtual u32 getPowerLevel() override;
    virtual void m29() override;
    virtual void m30() override;
    virtual void m31() override;
    /// Marks the element as released, detaches its physics user tag and immediately removes its
    /// rigid body from the physics world; the create functions call this on failure right before
    /// deleting the element.
    virtual void destroy() override;
    virtual void m33() override;
    virtual void m34() override;
    virtual void m35() override;
    virtual void m36() override;
    virtual void m37() override;
    virtual void m38() override;

    /// Registers the element with the chemical world.
    void emitWrap(const ElementName& name, World* world);

    /// True once the element has been emitted into the chemical world.
    bool isEmitted() const { return _10 != nullptr; }

private:
    void* _10;                // 0x10
    u16 mFlags;               // 0x18
    u16 _1a;                  // 0x1a
    void* _20;                // 0x20
    ElementUserTag mUserTag;  // 0x28
};
KSYS_CHECK_SIZE_NX150(Element, 0x48);

}  // namespace ksys::chm
