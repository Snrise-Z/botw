#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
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

    /// Recomputes the element's centre (which the element stores in its physics user tag) from
    /// its rigid body. Called by ElementInstance::updateOwnerCenter.
    virtual void updateOwnerCenter();
    virtual void m3();
    /// Places the element's rigid body at the given transform.
    virtual void setTransform(const sead::Matrix34f& matrix);
    /// Writes the transform of the element's rigid body into the given matrix.
    virtual void getTransform(sead::Matrix34f* matrix) const;
    /// The element's centre; the element returns the position stored in its physics user tag.
    virtual const sead::Vector3f& getCenter() const;
    virtual f32 m7();
    virtual void m8();
    virtual bool m9();
    /// True while the element's rigid body is part of a physics world.
    virtual bool isAddedToWorld() const;
    /// Refreshes the debug colouring of the element's rigid body. Called by
    /// ElementInstance::updateDebugColor.
    virtual void updateDebugColor();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual bool m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    /// The volume of the element's rigid body.
    virtual f32 getVolume() const;
    virtual f32 m23();
    /// The radius stored in the element's physics user tag.
    virtual f32 getRadius() const;
    virtual s32 m25() const;
    virtual u32 m26();

    virtual ~ElementBase();

    virtual void m29();
    /// Detaches the element's rigid body from the physics world.
    virtual void removeFromWorld();
    /// Detaches the element's rigid body from the physics world and resets its links.
    virtual void removeFromWorldAndResetLinks();
    virtual void m32();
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
