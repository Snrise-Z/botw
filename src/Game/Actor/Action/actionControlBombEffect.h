#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ControlBombEffect : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(ControlBombEffect, AreaActionBase)
public:
    explicit ControlBombEffect(const InitArg& arg);
    ~ControlBombEffect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;

    // 0x38: contact layers observed by this action (a single object sensor).
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
};
KSYS_CHECK_SIZE_NX150(ControlBombEffect, 0x48);

}  // namespace uking::action
