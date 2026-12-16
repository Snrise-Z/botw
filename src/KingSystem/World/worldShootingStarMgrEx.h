#pragma once

#include <container/seadObjArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldShootingStar.h"
#include "KingSystem/World/worldShootingStarMgr.h"

namespace ksys::world {

class ShootingStarMgrEx : public ShootingStarMgr {
public:
    ShootingStarMgrEx();
    ~ShootingStarMgrEx() override;

    void spawnStar() override;

    friend void calcShootingStarDLC(ShootingStar* star);

protected:
    void init_(sead::Heap* heap) override;
    void calc_() override;
    void drawDebug2() override;

private:
    /// Loads the DLC shooting star list from the map's static mubin.
    /// (0x71010cfe18, not decompiled yet.)
    void setupStars();

    sead::ObjArray<ShootingStar> mStars;   // 0x30
    sead::FixedSafeString<32> mFieldName;  // 0x50
};
KSYS_CHECK_SIZE_NX150(ShootingStarMgrEx, 0x88);

}  // namespace ksys::world
