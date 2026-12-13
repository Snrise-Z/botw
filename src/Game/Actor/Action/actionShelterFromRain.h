#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys {
class Message;
class MessageAck;
}  // namespace ksys

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::action {

/// Area action that shelters actors (e.g. NPCs) from the rain.
class ShelterFromRain : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(ShelterFromRain, AreaActionBase)
public:
    explicit ShelterFromRain(const InitArg& arg);
    ~ShelterFromRain() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& message) override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const int* mShelterFromRainTagType_m{};
    // 0x40: contact layers observed by this action.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // 0x50: set once the sheltered actor acknowledges the shelter request.
    bool mIsSheltered{};
    // 0x51: set while a shelter request has been sent this frame.
    bool mSentShelterRequest{};
    // 0x54: the owner's matrix, sent along with the shelter request.
    sead::Matrix34f mShelterMtx;
};
KSYS_CHECK_SIZE_NX150(ShelterFromRain, 0x88);

}  // namespace uking::action
