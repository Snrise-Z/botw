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
    /// Whether the element is updated even while the chemical world defers normal element updates.
    /// The base implementation is true only for elements emitted with ElementName kind 1
    /// (lightning shockwaves).
    virtual bool isDynamicElement();
    virtual void m10();
    /// Updates the physics debug colour of the element's rigid body from the per-element-type
    /// debug colour tables.
    virtual void updateDebugColor();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    /// Whether the element contributes a wind effect to the chemical objects it overlaps.
    /// The base implementation returns false; wind elements override it.
    virtual bool hasWindInfluence();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    /// Returns the element's power level: 1 for the default level and 2 for stronger elements.
    virtual u32 getPowerLevel();

    virtual ~ElementBase();

    virtual void m29();
    virtual void m30();
    virtual void m31();
    /// Marks the element as released, detaches its physics user tag and immediately removes its
    /// rigid body from the physics world. The create functions call this on failure before
    /// deleting the element.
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
