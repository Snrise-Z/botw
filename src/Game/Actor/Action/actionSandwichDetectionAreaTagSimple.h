#pragma once

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SandwichDetectionAreaTagSimple : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(SandwichDetectionAreaTagSimple, AreaActionBase)
public:
    explicit SandwichDetectionAreaTagSimple(const InitArg& arg);
    ~SandwichDetectionAreaTagSimple() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void preObserve() override;
    void postObserve() override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;

    // 0x38: the contact layers that are reported to actors in the area.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // 0x48: set while an actor matching the detection conditions is inside the area.
    bool mTargetInArea{};
    // 0x49: value of mTargetInArea on the previous frame, for edge detection.
    bool mTargetInAreaPrev{};
};
KSYS_CHECK_SIZE_NX150(SandwichDetectionAreaTagSimple, 0x50);

}  // namespace uking::action
