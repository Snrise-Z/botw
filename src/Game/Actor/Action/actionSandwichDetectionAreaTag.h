#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actCollisionBodyIterator.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::action {

class SandwichDetectionAreaTag : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(SandwichDetectionAreaTag, AreaActionBase)
public:
    explicit SandwichDetectionAreaTag(const InitArg& arg);
    ~SandwichDetectionAreaTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void preObserve() override;
    void postObserve() override;
    bool shouldSkipCollisionBodyForPreviousAreas(const uking::act::CollisionBodyIterator& body,
                                                 s32 prev_area_col) override;
    bool shouldSkipContactPointForPreviousAreas(const ksys::phys::ContactPointInfo::Iterator& point,
                                                s32 prev_area_col) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;

    // 0x38: the contact layers that are reported to actors in the area.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // 0x48: per-slot observation table, reset to 0xff at the start of every observation pass
    // (constructor and preObserve) before actors are observed. No decompiled function reads it yet.
    u8 mObservedActorFlags[0x100];
    // 0x148: set while an actor matching the detection conditions is inside the area.
    bool mTargetInArea;
    // 0x149: value of mTargetInArea on the previous frame, for edge detection.
    bool mTargetInAreaPrev;
};
KSYS_CHECK_SIZE_NX150(SandwichDetectionAreaTag, 0x150);

}  // namespace uking::action
