#pragma once

#include "Game/Actor/Action/actionNavMeshWalk.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianMiniGuardNavMeshWalk : public NavMeshWalk {
    SEAD_RTTI_OVERRIDE(GuardianMiniGuardNavMeshWalk, NavMeshWalk)
public:
    explicit GuardianMiniGuardNavMeshWalk(const InitArg& arg);
    ~GuardianMiniGuardNavMeshWalk() override;

    void loadParams_() override;

protected:
    void playMoveAS() override;

    // static_param at offset 0xa8
    const int* mASSlot_s{};
    // static_param at offset 0xb0
    sead::SafeString mASName_s{};
};
KSYS_CHECK_SIZE_NX150(GuardianMiniGuardNavMeshWalk, 0xc0);

}  // namespace uking::action
