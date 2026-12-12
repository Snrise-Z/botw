#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Sound/sndSoundReverbArea.h"

namespace sead {
class PrimitiveDrawer;
}

namespace ksys::snd {

class SoundReverbAreaTagAction : public uking::action::AreaActionBase, public SoundReverbArea {
    SEAD_RTTI_OVERRIDE(SoundReverbAreaTagAction, uking::action::AreaActionBase)
public:
    explicit SoundReverbAreaTagAction(const InitArg& arg);
    ~SoundReverbAreaTagAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;
    void drawDebugShape_(sead::PrimitiveDrawer* drawer, bool drawOuter, bool drawInner) override;

    // map_unit_param at offset 0x70
    const float* mReverbSendAdd_m{};
    // map_unit_param at offset 0x78
    const float* mReverbTimeAdd_m{};
    // map_unit_param at offset 0x80
    const float* mEarlyReflectionFeedbackAdd_m{};
    // map_unit_param at offset 0x88
    const float* mRoomHfAdd_m{};
    // map_unit_param at offset 0x90
    const float* mReverbAdd_m{};
    // map_unit_param at offset 0x98
    const float* mMerginDistance_m{};

    // 0xa0: contact layers observed by this action.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // 0xb0: last measured contact distance for each area collision.
    f32 mAreaDistances[32];

    // 0x130: whether the resolved parameter values should be used instead of the map unit params.
    bool mUseResolvedParams{};
    // 0x134: copied from the map unit params when they are present.
    f32 mResolvedReverbSendAdd{};
    f32 mResolvedReverbTimeAdd{};
    f32 mResolvedEarlyReflectionFeedbackAdd{};
    f32 mResolvedRoomHfAdd{};
    f32 mResolvedReverbAdd{};
    f32 mResolvedMerginDistance{};
};
KSYS_CHECK_SIZE_NX150(SoundReverbAreaTagAction, 0x150);

}  // namespace ksys::snd
