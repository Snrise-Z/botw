#pragma once

#include "Game/Actor/Area/Action/actionAreaActorObserve.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaActorObserveByActorTag : public AreaActorObserve {
    SEAD_RTTI_OVERRIDE(AreaActorObserveByActorTag, AreaActorObserve)
public:
    explicit AreaActorObserveByActorTag(const InitArg& arg);
    ~AreaActorObserveByActorTag() override;

    bool init_(sead::Heap* heap) override;
    void applyParams() override;
    void loadMapUnitParams() override;
    bool isObserveTarget(ksys::act::ActorLinkConstDataAccess* accessor) override;

protected:
    /// Hash of the actor tag that the observed actors must have.
    // 0x60
    u32 mTagHash = 0;
    // map_unit_param at offset 0x68
    sead::SafeString mTag_m{};
};
KSYS_CHECK_SIZE_NX150(AreaActorObserveByActorTag, 0x78);

}  // namespace uking::action
