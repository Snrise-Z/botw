#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

class BowShoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BowShoot, ksys::act::ai::Ai)
public:
    explicit BowShoot(const InitArg& arg);
    ~BowShoot() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    friend void createBowExtraArrowActors(BowShoot* ai, bool delete_existing);

    // 0x38
    u8 _38[0x8];
    // The handles of the extra arrow actors that have been created.
    // 0x40
    ksys::act::BaseProcHandle mArrowHandles[20];
    // 0x180
    u8 _180[0x40];
    // The name of the arrow actor to create (e.g. "NormalArrow").
    // 0x1c0
    sead::FixedSafeString<32> mArrowName;
};
KSYS_CHECK_SIZE_NX150(BowShoot, 0x1f8);

}  // namespace uking::ai
