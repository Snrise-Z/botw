#pragma once

#include <prim/seadSafeString.h>
#include "Game/Amiibo/amiiboHistory.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class NavMeshAreaSearchQuery;
}

namespace uking::action {

class CreateEpona : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CreateEpona, ksys::act::ai::Action)
public:
    explicit CreateEpona(const InitArg& arg);
    ~CreateEpona() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mAreaSearchCharacterRadius_s{};
    // static_param at offset 0x28
    const float* mAreaThreshold_s{};
    // static_param at offset 0x30
    const float* mAreaSearchRadius_s{};
    // static_param at offset 0x38
    const float* mCreateStartRate_s{};

    /// The amiibo data copied from AmiiboMgr when the action is entered.
    AmiiboHistory mHistory{};                           // 0x40
    ksys::act::BaseProcHandle mHandle;                  // 0x198
    ksys::phys::NavMeshAreaSearchQuery* mQuery = nullptr;  // 0x1a8
};
KSYS_CHECK_SIZE_NX150(CreateEpona, 0x1b0);

}  // namespace uking::action
