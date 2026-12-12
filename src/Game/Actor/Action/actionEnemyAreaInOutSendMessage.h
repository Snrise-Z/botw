#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/Action/actionAreaInOutSendMessage.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EnemyAreaInOutSendMessage : public AreaInOutSendMessage {
    SEAD_RTTI_OVERRIDE(EnemyAreaInOutSendMessage, AreaInOutSendMessage)
public:
    explicit EnemyAreaInOutSendMessage(const InitArg& arg);
    ~EnemyAreaInOutSendMessage() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;
    void onActorEnter(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void onActorLeave(ksys::act::ActorLinkConstDataAccess* accessor) override;

protected:
    void calc_() override;

    // static_param at offset 0x68
    const int* mMessageID_s{};
    // 0x70: sensor layers that this area reports to the observer.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
};
KSYS_CHECK_SIZE_NX150(EnemyAreaInOutSendMessage, 0x80);

}  // namespace uking::action
