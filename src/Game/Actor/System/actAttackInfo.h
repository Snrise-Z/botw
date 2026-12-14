#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/System/actHitInfoBaseMaybe.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Records a single hit that was registered by an attack sensor.
class AttackInfo : public HitInfoBaseMaybe {
public:
    AttackInfo();
    ~AttackInfo();

    /* 0x50 */ ksys::act::BaseProcLink mProcLink;
    /* 0x60 */ ksys::phys::ContactLayer mContactLayer = ksys::phys::ContactLayer::SensorEnd;
    /// Name of the body that was hit.
    /* 0x68 */ sead::SafeString mBodyName = sead::SafeString::cEmptyString;
};
KSYS_CHECK_SIZE_NX150(AttackInfo, 0x78);

}  // namespace uking::act
