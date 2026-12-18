#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class OwnedHorseObserveAction : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(OwnedHorseObserveAction, AreaActionBase)
public:
    explicit OwnedHorseObserveAction(const InitArg& arg);
    ~OwnedHorseObserveAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    sead::SafeString mSaveFlag_m{};

    // 0x48: contact layers observed by this action.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // 0x58: set by observeActor() when the observed actor is the owned horse.
    bool mIsObservingOwnedHorse = false;
    // 0x59: whether the save flag is currently set; -1 means it is not known yet.
    s8 mSaveFlagState = -1;
};
KSYS_CHECK_SIZE_NX150(OwnedHorseObserveAction, 0x60);

}  // namespace uking::action
