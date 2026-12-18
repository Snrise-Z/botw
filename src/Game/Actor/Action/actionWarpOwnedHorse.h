#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class WarpOwnedHorse : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WarpOwnedHorse, ksys::act::ai::Action)
public:
    explicit WarpOwnedHorse(const InitArg& arg);
    ~WarpOwnedHorse() override;

    void loadParams_() override;

protected:
    bool oneShot_() override;

    // 0x1c: transform sent along with the warp message
    sead::Matrix34f mMtx = sead::Matrix34f::ident;
    // 0x50
    ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(WarpOwnedHorse, 0x60);

}  // namespace uking::action
