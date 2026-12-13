#pragma once

#include <container/seadBuffer.h>

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::snd {

class SoundShieldingArea;

class SoundShieldingAreaTagAction : public uking::action::AreaActionBase {
    SEAD_RTTI_OVERRIDE(SoundShieldingAreaTagAction, uking::action::AreaActionBase)
public:
    explicit SoundShieldingAreaTagAction(const InitArg& arg);
    ~SoundShieldingAreaTagAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    const sead::Buffer<uking::act::ObserverContactLayer>* getContactLayers() const override;

protected:
    void calc_() override;

private:
    /// Rebuilds the list of actors that are linked to the sound shielding area.
    /// Not decompiled yet (the function at 0x7100ff3e48).
    void resetLinkedActors_();

    // map_unit_param at offset 0x38
    const f32* mMerginDistance_m{};
    // map_unit_param at offset 0x40
    const bool* mIsShieldChemicalWind_m{};
    // 0x48: contact layers observed by this action.
    sead::Buffer<uking::act::ObserverContactLayer> mContactLayers;
    // 0x58: last measured contact distance for each area collision.
    f32 mAreaDistances[16]{};
    // 0x98: fade level to apply to the sound shielding area.
    f32 mFadeLevel{};
    // 0x9c: number of frames the fade level should be applied for.
    s32 mFadeCounter{};
    // 0xa0: sound shielding area this action is registered with.
    SoundShieldingArea* mSoundShieldingArea{};
};
KSYS_CHECK_SIZE_NX150(SoundShieldingAreaTagAction, 0xa8);

}  // namespace ksys::snd
