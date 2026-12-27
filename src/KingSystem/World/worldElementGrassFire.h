#pragma once

#include <xlink2/xlink2HandleELink.h>
#include "KingSystem/Chemical/chmElement.h"

namespace ksys::phys {
class SphereRigidBody;
}  // namespace ksys::phys

namespace ksys::world {

class GrassFirePoint;

/// Fire and heat have separate rigid bodies but share a point in the grass fire pool.
class ElementGrassFire : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementGrassFire, chm::Element)
public:
    ~ElementGrassFire() override;

    f32 calcInteractionMaybe(f32* out, const sead::Vector3f* position,
                             const chm::ObjectHolder* holder) override;
    f32 getReactionRate() override;
    f32 calcDistanceMaybe(const chm::ObjectHolder* holder) override;
    bool emit(const chm::ElementName& name, sead::Heap* heap) override;
    void emitToWorldMaybe(bool, bool fixed, bool) override;
    void onUpdate(f32 value) override;

private:
    const GrassFirePoint* mPoint;
    phys::SphereRigidBody* mRigidBody;
    s32 mNavMeshId;
    xlink2::HandleELink mELink;
};
KSYS_CHECK_SIZE_NX150(ElementGrassFire, 0x70);

class ElementGrassFireWarm : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementGrassFireWarm, chm::Element)
public:
    ~ElementGrassFireWarm() override;

    f32 calcInteractionMaybe(f32* out, const sead::Vector3f* position,
                             const chm::ObjectHolder* holder) override;
    f32 calcDirectionMaybe(sead::Vector3f* out, const sead::Vector3f* position) override;
    bool emit(const chm::ElementName& name, sead::Heap* heap) override;
    void emitToWorldMaybe(bool, bool fixed, bool) override;
    void onUpdate(f32 value) override;

private:
    const GrassFirePoint* mPoint;
    phys::SphereRigidBody* mRigidBody;
};
KSYS_CHECK_SIZE_NX150(ElementGrassFireWarm, 0x58);

}  // namespace ksys::world
