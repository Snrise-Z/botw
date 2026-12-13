#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class AreaHorseSpeedLimitAction : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaHorseSpeedLimitAction, AreaActionBase)
public:
    explicit AreaHorseSpeedLimitAction(const InitArg& arg);
    ~AreaHorseSpeedLimitAction() override;

    bool init_(sead::Heap* heap) override;
    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    // 0x38: contact layers that this action observes.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
};
KSYS_CHECK_SIZE_NX150(AreaHorseSpeedLimitAction, 0x48);

}  // namespace uking::action
