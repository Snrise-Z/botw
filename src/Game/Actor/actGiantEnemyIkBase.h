#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class IkControllerBase;
}

namespace uking::act {

class GiantEnemy;

/// Drives the giant's two IK controllers from animation events. Either controller can be absent.
class GiantEnemyIkBase {
    SEAD_RTTI_BASE(GiantEnemyIkBase)

public:
    virtual void reset();
    virtual void calc();
    virtual ~GiantEnemyIkBase() = default;
    virtual void clearLegIkDeepRaycast();
    virtual ksys::phys::IkControllerBase* getArmIk();
    virtual void* getIkController();
    virtual void setLegIkEnabled(bool enabled);
    virtual void setLegIkEnabledByBone(const sead::SafeString& name, bool enabled);
    virtual void setLegIkDeepRaycastByBone(const sead::SafeString& name, bool enabled);

protected:
    /* 0x08 */ GiantEnemy* mGiant;
};
KSYS_CHECK_SIZE_NX150(GiantEnemyIkBase, 0x10);

}  // namespace uking::act
