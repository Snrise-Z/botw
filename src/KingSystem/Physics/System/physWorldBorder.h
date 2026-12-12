#pragma once

#include <Havok/Physics2012/Dynamics/World/BroadPhaseBorder/hkpBroadPhaseBorder.h>
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

class hkpWorld;

namespace ksys::phys {

class WorldBorder : public hkpBroadPhaseBorder {
public:
    WorldBorder(ContactLayerType layer_type, hkpWorld* world);
    ~WorldBorder() override;

    void maxPositionExceededCallback(hkpEntity* body) override;

private:
    ContactLayerType mLayerType;  // 0x78
};
KSYS_CHECK_SIZE_NX150(WorldBorder, 0x80);

}  // namespace ksys::phys
