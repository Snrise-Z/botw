#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionASController.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProcHandle;
}

namespace ksys::act::ai {
class ActionBase;
struct InlineParamPack;
}  // namespace ksys::act::ai

namespace sead {
class Heap;
}

namespace uking::action {

/// Drives the placement of the actor that a "follow ignite" action is attached to.
class PlaceIgniteActorASController : public ASController {
    SEAD_RTTI_OVERRIDE(PlaceIgniteActorASController, ASController)
public:
    explicit PlaceIgniteActorASController(ksys::act::ai::ActionBase* owner);
    ~PlaceIgniteActorASController() override;

    bool init(sead::Heap* heap) override;
    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool handleMessage(const ksys::Message& message) override;

private:
    // static_param at offset 0x18: the key of the parts actor to create.
    sead::SafeString mMemoryPartsName_s{};
    // dynamic_param at offset 0x28: the handle of the actor that is being created.
    ksys::act::BaseProcHandle** mIgniteHandle_d{};
    // 0x30: one-byte state that enter() resets; its purpose is not known yet.
    u8 mState = 0;
};
KSYS_CHECK_SIZE_NX150(PlaceIgniteActorASController, 0x38);

/// Places the actor created by @a controller's ignite handle and attaches it to the owner of
/// @a controller. The body (0x71002a81d4) has not been decompiled yet; only its signature is
/// known.
void placeAndAttachCreatedActor(PlaceIgniteActorASController* controller,
                                ksys::act::BaseProcHandle* handle);

}  // namespace uking::action
