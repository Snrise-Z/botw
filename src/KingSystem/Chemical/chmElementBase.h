#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Chemical/chmElementName.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::chm {

class ObjectHolder;

/// Base class for the chemical elements the game spawns in the world.
///
/// An element is a short-lived physical object that the chemical simulation emits into a
/// `World` (fire, water, wind, ...). The element owns a rigid body plus a physics user tag and
/// is simulated through the ElementInstances the world creates for it.
///
/// Most of the virtuals below are queries and hooks of that simulation; the base class provides
/// neutral defaults (no-ops, 0, false or 1.0f) and the concrete elements answer or act on them.
/// Only a few concrete overrides have been decompiled (ElementDirectionalWindOrGust's
/// `isDynamicElement`, `hasWindInfluence` and `getPowerLevel`), so where a slot's purpose could
/// not be determined from its callers in the original binary the name is marked `Maybe`.
class ElementBase {
    SEAD_RTTI_BASE(ElementBase)
public:
    explicit ElementBase(sead::Heap* heap) : mHeap(heap) {}

    /// Recomputes the element's centre (which the element stores in its physics user tag) from
    /// its rigid body. Called by ElementInstance::updateOwnerCenter.
    virtual void updateOwnerCenter();
    /// Per-update hook; the element passes the value on to `onUpdate` while it is still part of
    /// a world.
    virtual void update(f32 value);
    /// Places the element's rigid body at the given transform.
    virtual void setTransform(const sead::Matrix34f& matrix);
    /// Writes the transform of the element's rigid body into the given matrix.
    virtual void getTransform(sead::Matrix34f* matrix) const;
    /// The element's centre; the element returns the position stored in its physics user tag.
    virtual const sead::Vector3f& getCenter() const;
    /// Height of the element's rigid body: the lowest point of its world-space bounding box.
    /// The element returns 0 when it has no rigid body.
    virtual f32 getHeight() const;
    /// Per-update hook; the element passes it on to `onRefresh` while it is still part of a
    /// world.
    virtual void refresh();
    /// Whether the element is updated even while the chemical world defers normal element
    /// updates. The default implementation returns false; wind elements override it.
    virtual bool isDynamicElement();
    /// True while the element's rigid body is part of a physics world.
    virtual bool isAddedToWorld() const;
    /// Updates the debug colour of the element's rigid body from the per-element-type debug colour
    /// tables. Called by ElementInstance::updateDebugColor.
    virtual void updateDebugColor();
    /// Sets the active state of the element; the element ignores it.
    virtual void setActive(bool active);
    /// Element-vs-element interaction the chemical simulation runs: the element evaluates its
    /// rigid body against the given position reported by `holder` and writes its result to
    /// `out`. Returns a rate of its ElementInstance.
    virtual f32 calcInteractionMaybe(f32* out, const sead::Vector3f* position,
                                     const ObjectHolder* holder);
    /// Normalises the direction from the element's centre to the given position into `out` and
    /// returns a rate of its ElementInstance.
    virtual f32 calcDirectionMaybe(sead::Vector3f* out, const sead::Vector3f* position);
    /// Element-vs-element interaction the chemical simulation runs: the element zeroes `out`,
    /// evaluates its rigid body against the given position and `holder` and returns a rate.
    virtual f32 calcReactionMaybe(sead::Vector3f* out, const sead::Vector3f* position,
                                  const ObjectHolder* holder, f32 value);
    /// Rate the chemical simulation asks of an element for one of its ElementInstances; the
    /// element returns 0.0f without a rigid body, the value its instance provides, or 1.0f.
    virtual f32 getReactionRate();
    /// Rate queried next to `getReactionRate`; the element returns the value stored in its
    /// ElementInstance (0.0f when it has none).
    virtual f32 getReactionRateMaybe();
    /// Whether the element contributes a wind effect to the chemical objects it overlaps. The
    /// default implementation returns false; wind elements override it.
    virtual bool hasWindInfluence();
    /// Distance between the element and the given chemical body, clamped by a value that body
    /// reports.
    virtual f32 calcDistanceMaybe(const ObjectHolder* holder);
    /// Element-specific rate the chemical simulation queries; the elements return 1.0f.
    virtual f32 getElementRateMaybe();
    /// Applies the element to the given chemical body.
    virtual void applyToOtherMaybe(const ObjectHolder* holder);
    /// The volume of the element's rigid body.
    virtual f32 getVolume() const;
    /// Volume-derived value the element evaluates from its rigid body: the body's volume is
    /// multiplied by 3, snapped and scaled by 0.25. The elements return 1.0f when they have no
    /// rigid body.
    virtual f32 getScaledVolumeMaybe();
    /// The radius stored in the element's physics user tag.
    virtual f32 getRadius() const;
    /// State the chemical simulation compares against 2; the element returns the value stored
    /// in its ElementInstance (0 when it has none).
    virtual s32 getStateMaybe() const;
    /// Returns the element's power level: 1 for the default level and 2 for stronger elements.
    /// The default implementation returns 1.
    virtual u32 getPowerLevel();

    virtual ~ElementBase();

    /// Called after an ElementInstance is created. Element::emitWrap registers it only on success.
    virtual bool emit(const ElementName& name, sead::Heap* heap);
    /// Detaches the element's rigid body from the physics world.
    virtual void removeFromWorld();
    /// Detaches the element's rigid body from the physics world and resets its links.
    virtual void removeFromWorldAndResetLinks();
    /// Releases the element: detaches its physics user tag and immediately removes its rigid body
    /// from the physics world. The default implementation does nothing.
    virtual void destroy();
    /// Called when the chemical world's update flags change. Grass fire and lightning elements
    /// use the second flag to fix or release their rigid bodies without losing velocity.
    virtual void emitToWorldMaybe(bool first, bool second, bool third);
    /// Marks the ElementInstance the element belongs to.
    virtual void markInstance();
    /// Hook `update` forwards to while the element is still part of a world.
    virtual void onUpdate(f32 value);
    /// Hook `refresh` forwards to while the element is still part of a world.
    virtual void onRefresh();
    /// Whether the element's rigid body counts as detached; the elements return true.
    virtual bool isDetachedMaybe();
    /// Hook `destroy` calls after the rigid body has been detached immediately.
    virtual void onShutdown();

protected:
    sead::Heap* mHeap;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ElementBase, 0x10);

}  // namespace ksys::chm
