#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class GanonNormalRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonNormalRoot, ksys::act::ai::Ai)
public:
    explicit GanonNormalRoot(const InitArg& arg);
    ~GanonNormalRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool ensureEnemyTargetFromAwareness();

    sead::SafeArray<ksys::act::BaseProcHandle, 4> mWeaponHandles;
    sead::SafeArray<ksys::act::BaseProcLink, 4> mWeaponLinks;
};
KSYS_CHECK_SIZE_NX150(GanonNormalRoot, 0xb8);

}  // namespace uking::ai
