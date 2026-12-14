#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace ksys::phys {
class RigidBody;
}

namespace uking::action {

class AreaBottomTag : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaBottomTag, AreaActionBase)
public:
    explicit AreaBottomTag(const InitArg& arg);
    ~AreaBottomTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    bool shouldIgnoreBody(const ksys::phys::RigidBody* body) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;

    // 0x38: contact layers observed by this action.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
};
KSYS_CHECK_SIZE_NX150(AreaBottomTag, 0x48);

}  // namespace uking::action
