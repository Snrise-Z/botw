#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionASController.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProcHandle;
}

namespace uking::action {

/// Drives the actor that a "force ignite carried actor" action attaches to.
/// Only the interface needed by the actions that embed it is modelled here.
class ConnectIgniteActorASController : public ASController {
    SEAD_RTTI_OVERRIDE(ConnectIgniteActorASController, ASController)
public:
    /// Values of the controller's state that the owning action checks.
    enum class State : s32 {
        /// The owning action finishes.
        Ready = 3,
        /// The owning action fails.
        Failed = 4,
    };

    /// The body (0x71002a7924) has not been decompiled yet; only its signature is known.
    explicit ConnectIgniteActorASController(ksys::act::ai::ActionBase* owner);
    /// The body (0x71002a795c) has not been decompiled yet; only its signature is known.
    ~ConnectIgniteActorASController() override;

    /// The body (0x71002a7a98) has not been decompiled yet; only its signature is known.
    bool init(sead::Heap* heap) override;
    /// The body (0x71002a7b08) has not been decompiled yet; only its signature is known.
    void enter(ksys::act::ai::InlineParamPack* params) override;
    /// The body (0x71002a7b4c) has not been decompiled yet; only its signature is known.
    void calc() override;
    /// The body (0x71002a7d20) has not been decompiled yet; only its signature is known.
    void leave() override;
    /// The body (0x71002a7d24) has not been decompiled yet; only its signature is known.
    void loadParams() override;

    // 0x18
    const int* _18{};
    // 0x20
    ksys::act::BaseProcHandle** _20{};
    // 0x28
    State mState{};
    // 0x30: name of the actor part that the controller attaches to
    sead::SafeString mActorPartsName{};
};
KSYS_CHECK_SIZE_NX150(ConnectIgniteActorASController, 0x40);

/// The body (0x71002a7a38) has not been decompiled yet; only its signature is known.
void connectCalcChildWhenProcReady(ConnectIgniteActorASController* controller);

}  // namespace uking::action
