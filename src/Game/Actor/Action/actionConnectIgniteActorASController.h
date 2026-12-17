#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionASController.h"

namespace ksys::act {
class BaseProcHandle;
}

namespace uking::action {

/// Drives the actor that a "force ignite carried actor" action attaches to.
/// Only the interface needed by the actions that embed it is modelled here.
class ConnectIgniteActorASController : public ASController {
    SEAD_RTTI_OVERRIDE(ConnectIgniteActorASController, ASController)
public:
    /// Progress of the controller, read by the owning action to decide whether to finish.
    enum class State : s32 {
        /// The sequence event that starts the ignition has not fired yet.
        WaitForEvent = 0,
        /// The actor handle has to be attached to the grab bone.
        AttachHandle = 1,
        /// The attached actor is being waited for.
        WaitForChild = 2,
        /// The attached actor is ready; the owning action can finish.
        Ready = 3,
        /// The attached actor is gone; the owning action fails.
        Failed = 4,
    };

    explicit ConnectIgniteActorASController(ksys::act::ai::ActionBase* owner);
    ~ConnectIgniteActorASController() override;

    bool init(sead::Heap* heap) override;
    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    // dynamic_param at offset 0x18
    const int* mGrabIdx_d{};
    // dynamic_param at offset 0x20
    ksys::act::BaseProcHandle** mIgniteHandle_d{};
    // 0x28
    State mState{};
    // static_param at offset 0x30
    sead::SafeString mPartsKey_s{};
};
KSYS_CHECK_SIZE_NX150(ConnectIgniteActorASController, 0x40);

/// Makes the actor linked by @a controller the calc child of the controller's owner once it is
/// ready.
void connectCalcChildWhenProcReady(ConnectIgniteActorASController* controller);

}  // namespace uking::action
