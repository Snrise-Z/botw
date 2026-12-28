#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// A ground or steep-surface contact recorded by an actor's contact collector.
struct OnGroundContact {
    void setContactRecord(const sead::Vector3f& pos, const sead::Vector3f& normal,
                          const ksys::act::ActorLinkConstDataAccess* other,
                          const ksys::phys::MaterialMask& other_material,
                          const ksys::phys::MaterialMask& material);

    /* 0x00 */ sead::Vector3f position{0.0f, 0.0f, 0.0f};
    /* 0x0c */ sead::Vector3f separatingNormal{0.0f, 0.0f, 1.0f};
    /* 0x18 */ ksys::act::BaseProcLink link;
    ksys::phys::MaterialMask material;
    ksys::phys::MaterialMask otherMaterial;
};
KSYS_CHECK_SIZE_NX150(OnGroundContact, 0x58);

}  // namespace uking::act
