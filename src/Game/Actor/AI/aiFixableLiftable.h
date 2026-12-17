#pragma once

#include "Game/Actor/AI/aiSimpleLiftable.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class FixableLiftable : public SimpleLiftable {
    SEAD_RTTI_OVERRIDE(FixableLiftable, SimpleLiftable)
public:
    explicit FixableLiftable(const InitArg& arg);
    ~FixableLiftable() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void resetLiftState() override;

    /// Records the actor's current scale in #mFixedScale.
    virtual void updateScale();

    // static_param at offset 0xc8
    const float* mCancelFixedScale_s{};
    // map_unit_param at offset 0xd0
    const bool* mIsFixedPlace_m{};
    /// The actor's scale when the fixed state was set up (see resetLiftState()); calc_() drops
    /// the fixed state once the actor's scale has shrunk by at least #mCancelFixedScale_s.
    // 0xd8
    f32 mFixedScale{1.0f};
};
KSYS_CHECK_SIZE_NX150(FixableLiftable, 0xe0);

}  // namespace uking::ai
