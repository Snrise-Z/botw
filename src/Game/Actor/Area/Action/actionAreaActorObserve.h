#pragma once

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class AreaActorObserve : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaActorObserve, AreaActionBase)
public:
    explicit AreaActorObserve(const InitArg& arg);
    ~AreaActorObserve() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

    virtual void loadMapUnitParams();
    void preObserve() override;
    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void postObserve() override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;
    virtual bool isObserveTarget(ksys::act::ActorLinkConstDataAccess* accessor);

protected:
    // 0x34
    s32 mObservedCount = 0;
    // map_unit_param at offset 0x38
    const int* mCount_m{};
    // map_unit_param at offset 0x40
    const bool* mIsSendMessage_m{};
    // map_unit_param at offset 0x48
    const bool* mDefaultBasicSignal_m{};
    // 0x50
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
};

}  // namespace uking::action
