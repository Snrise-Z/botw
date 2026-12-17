#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

/// Base class for the chemical elements the game spawns in the world.
class ElementBase {
    SEAD_RTTI_BASE(ElementBase)
public:
    explicit ElementBase(sead::Heap* heap) : mHeap(heap) {}

    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    /// Whether the element is dynamic. The default implementation returns false.
    virtual bool isDynamicElement();
    virtual void m10();
    /// Updates the element's debug colour. The default implementation does nothing.
    virtual void updateDebugColor();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    /// Whether the element contributes a wind effect. The default implementation returns false.
    virtual bool hasWindInfluence();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    /// Returns the element's power level. The default implementation returns 1.
    virtual u32 getPowerLevel();

    virtual ~ElementBase();

    virtual void m29();
    virtual void m30();
    virtual void m31();
    /// Releases the element. The default implementation does nothing.
    virtual void destroy();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();

protected:
    sead::Heap* mHeap;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ElementBase, 0x10);

}  // namespace ksys::chm
