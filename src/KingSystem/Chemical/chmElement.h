#pragma once

#include <math/seadMatrix.h>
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

    void updateOwnerCenter() override;
    void m3() override;
    void setTransform(const sead::Matrix34f& matrix) override;
    void getTransform(sead::Matrix34f* matrix) const override;
    const sead::Vector3f& getCenter() const override;
    f32 m7() override;
    void m8() override;
    bool m9() override;
    bool isAddedToWorld() const override;
    void updateDebugColor() override;
    void m12() override;
    void m13() override;
    void m14() override;
    void m15() override;
    void m16() override;
    void m17() override;
    bool m18() override;
    void m19() override;
    void m20() override;
    void m21() override;
    f32 getVolume() const override;
    f32 m23() override;
    f32 getRadius() const override;
    s32 m25() const override;
    u32 m26() override;
    void m29() override;
    void removeFromWorld() override;
    void removeFromWorldAndResetLinks() override;
    void m32() override;
    void m33() override;
    void m34() override;
    void m35() override;
    void m36() override;
    void m37() override;
    void m38() override;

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
