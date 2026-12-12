#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class AreaOutRecreateActorAction : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaOutRecreateActorAction, AreaActionBase)
public:
    explicit AreaOutRecreateActorAction(const InitArg& arg);
    ~AreaOutRecreateActorAction() override;

    bool init_(sead::Heap* heap) override;
    void preObserve() override;
    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void postObserve() override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    // 0x38: contact layers that are sent out by this action.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // 0x48: indices of the map objects that were observed in the current frame.
    sead::SafeArray<u32, 4> mObservedObjectIdxs{};
    // 0x58
    s32 mNumObservedObjectIdxs = 0;
};
KSYS_CHECK_SIZE_NX150(AreaOutRecreateActorAction, 0x60);

}  // namespace uking::action
