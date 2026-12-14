#pragma once

#include "Game/Actor/Action/actionASController.h"

namespace ksys::act::ai {
class ActionBase;
struct InlineParamPack;
}  // namespace ksys::act::ai

namespace sead {
class Heap;
}

namespace uking::action {

/// Drives the placement of the actor that a "follow ignite" action is attached to.
/// Only the interface needed by the actions that embed it is modelled here.
class PlaceIgniteActorASController : public ASController {
public:
    explicit PlaceIgniteActorASController(ksys::act::ai::ActionBase* owner);
    ~PlaceIgniteActorASController() override;

    bool init(sead::Heap* heap) override;
    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool handleMessage(const ksys::Message& message) override;
};

}  // namespace uking::action
