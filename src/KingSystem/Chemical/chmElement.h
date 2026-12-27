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

class ElementInstance;
class World;

/// A chemical element that can be spawned in the world. The element owns a sub-heap and a
/// physics user tag, and is registered in the chemical element manager.
class Element : public ElementBase {
    SEAD_RTTI_OVERRIDE(Element, ElementBase)
public:
    Element(const ElementName& name, sead::Heap* heap, bool flag);
    ~Element() override;

    void updateOwnerCenter() override;
    void update(f32 value) override;
    void setTransform(const sead::Matrix34f& matrix) override;
    void getTransform(sead::Matrix34f* matrix) const override;
    const sead::Vector3f& getCenter() const override;
    f32 getHeight() const override;
    void refresh() override;
    /// Whether the element is updated even while the chemical world defers normal element updates;
    /// an element whose dynamic flag is set also gets its update mode selected differently. The
    /// original returns true when the element has been emitted and the element instance's field at
    /// offset 0x78 is 1.
    bool isDynamicElement() override;
    bool isAddedToWorld() const override;
    /// Updates the debug colour of the element's rigid body from the per-element-type debug colour
    /// tables.
    void updateDebugColor() override;
    void setActive(bool active) override;
    f32 calcInteractionMaybe(f32* out, const sead::Vector3f* position,
                             const ObjectHolder* holder) override;
    f32 calcDirectionMaybe(sead::Vector3f* out, const sead::Vector3f* position) override;
    f32 calcReactionMaybe(sead::Vector3f* out, const sead::Vector3f* position,
                          const ObjectHolder* holder, f32 value) override;
    f32 getReactionRate() override;
    f32 getReactionRateMaybe() override;
    /// Whether the element contributes a wind effect to the chemical objects it overlaps.
    /// The original returns true for wind elements only.
    bool hasWindInfluence() override;
    f32 calcDistanceMaybe(const ObjectHolder* holder) override;
    f32 getElementRateMaybe() override;
    void applyToOtherMaybe(const ObjectHolder* holder) override;
    f32 getVolume() const override;
    f32 getScaledVolumeMaybe() override;
    f32 getRadius() const override;
    s32 getStateMaybe() const override;
    /// Returns the element's power level: 1 for the default level and 2 for stronger elements.
    u32 getPowerLevel() override;
    bool emit(const ElementName& name, sead::Heap* heap) override;
    void removeFromWorld() override;
    void removeFromWorldAndResetLinks() override;
    /// Marks the element as released, detaches its physics user tag and immediately removes its
    /// rigid body from the physics world; the create functions call this on failure right before
    /// deleting the element.
    void destroy() override;
    void emitToWorldMaybe(bool first, bool second, bool third) override;
    void markInstance() override;
    void onUpdate(f32 value) override;
    void onRefresh() override;
    bool isDetachedMaybe() override;
    void onShutdown() override;

    /// Registers the element with the chemical world.
    void emitWrap(const ElementName& name, World* world);

    /// True once the element has been emitted into the chemical world.
    bool isEmitted() const { return mInstance != nullptr; }
    ElementInstance* getInstance() const { return mInstance; }

private:
    /* 0x10 */ ElementInstance* mInstance = nullptr;
    u16 mFlags;               // 0x18
    u16 _1a;                  // 0x1a
    void* _20;                // 0x20
    ElementUserTag mUserTag;  // 0x28
};
KSYS_CHECK_SIZE_NX150(Element, 0x48);

}  // namespace ksys::chm
