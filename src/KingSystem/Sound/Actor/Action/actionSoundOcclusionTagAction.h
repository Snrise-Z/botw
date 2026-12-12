#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::snd {

class SoundOcclusionTagAction : public uking::action::AreaActionBase {
    SEAD_RTTI_OVERRIDE(SoundOcclusionTagAction, uking::action::AreaActionBase)
public:
    explicit SoundOcclusionTagAction(const InitArg& arg);
    ~SoundOcclusionTagAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    // The base class models the returned pointer as an integer handle (see ActorObserverBase).
    u32 getContactLayers() const override;

protected:
    void calc_() override;

    // 0x38: contact layers observed by this action.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // static_param at offset 0x48
    const float* mOcclusionLevel_s{};
    // 0x50: 0 on the field, 1 in CDungeon.
    u32 mMode{};
};

}  // namespace ksys::snd
