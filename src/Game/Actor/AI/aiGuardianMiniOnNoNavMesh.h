#pragma once

#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class GuardianMiniOnNoNavMesh : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianMiniOnNoNavMesh, ksys::act::ai::Ai)
public:
    explicit GuardianMiniOnNoNavMesh(const InitArg& arg);
    ~GuardianMiniOnNoNavMesh() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Casts a ray straight down from five points around the actor to look for a rigid body
    /// belonging to an ice maker block, and links it if one is found.
    bool findIceMakerBlockBelow();

    /// Switches to the "on ice maker" child and marks the start of the ascend.
    void changeToOnIceMakerChild();

    /// Updates the ascend/landing state and notifies the ice maker block once the actor has landed.
    void updateLandingStateAndNotify();

    enum class State : u16 {
        AscendStarted = 1 << 0,
        Airborne = 1 << 1,
        Landed = 1 << 2,
    };

    // static_param at offset 0x38
    const int* mChangeToIceTimer_s{};
    // 0x40
    ksys::act::BaseProcLink mIceMakerProcLink;
    // 0x50
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    // 0x5c
    sead::TypedBitFlag<State, u16> mState{};
};
KSYS_CHECK_SIZE_NX150(GuardianMiniOnNoNavMesh, 0x60);

}  // namespace uking::ai
