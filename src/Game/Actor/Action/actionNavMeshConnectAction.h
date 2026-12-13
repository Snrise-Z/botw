#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class NavMeshConnectAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NavMeshConnectAction, ksys::act::ai::Action)
public:
    explicit NavMeshConnectAction(const InitArg& arg);
    ~NavMeshConnectAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    // The base class's trailing padding is reused, so this member starts at 0x1c.
    sead::Matrix34f mMatrix = sead::Matrix34f::ident;  // 0x1c
    f32 mTimer = 0.0f;                                 // 0x4c
    u8 mIsReady = 0;                                   // 0x50
    u8 mIsBodyInWorld = 0;                             // 0x51
};
KSYS_CHECK_SIZE_NX150(NavMeshConnectAction, 0x58);

}  // namespace uking::action
