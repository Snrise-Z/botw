#pragma once

#include "Game/Actor/Action/actionNeckSpin.h"
#include "Game/Actor/actBeamHelper.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BeamNeckSpin : public NeckSpin {
    SEAD_RTTI_OVERRIDE(BeamNeckSpin, NeckSpin)
public:
    explicit BeamNeckSpin(const InitArg& arg);
    ~BeamNeckSpin() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Returns the name of the actor to create the beam with.
    virtual const sead::SafeString& getBeamActorName() const;
    /// Returns the key the beam actor is registered under.
    virtual const sead::SafeString& getBeamActorKey() const;
    /// Returns how many frames the beam is allowed to grow, or -1 for no limit.
    virtual s32 getMaxLengthTime() const;

protected:
    void calc_() override;

    // static_param at offset 0x68
    const float* mBeamRange_s{};
    // static_param at offset 0x70
    sead::SafeString mBeamBoneName_s{};
    // static_param at offset 0x80
    sead::SafeString mBeamActorKey_s{};
    // static_param at offset 0x90
    sead::SafeString mBeamActorName_s{};
    // static_param at offset 0xa0
    const sead::Vector3f* mMuzzleOffset_s{};
    // static_param at offset 0xa8
    const sead::Vector3f* mBeamDirection_s{};
    // map_unit_param at offset 0xb0
    const float* mBeamRange_m{};
    // 0xb8
    uking::act::BeamHelper mBeamHelper;
};
KSYS_CHECK_SIZE_NX150(BeamNeckSpin, 0x178);

}  // namespace uking::action
