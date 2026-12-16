#pragma once

#include "Game/Actor/actActorTimer.h"
#include "Game/Actor/actWizzrobeMagicWeatherUnit.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WizzrobeWeatherMagic : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WizzrobeWeatherMagic, ksys::act::ai::Ai)
public:
    explicit WizzrobeWeatherMagic(const InitArg& arg);
    ~WizzrobeWeatherMagic() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void calc_() override;

    void changeToPrepareChild();
    void changeToChantChild();
    void calcMagicSpawnPosFromASEvent(sead::Vector3f* out);

    /// The information about an AS entry that ASList::invokeSequenceCallback writes to its output
    /// argument: the entry's name followed by two numeric values.
    struct ASEntry {
        sead::SafeString name;  // 0x00
        f32 value;              // 0x10
        s32 _14;  // 0x14: written by the ASList::invokeSequenceCallback callback, not read here
    };
    KSYS_CHECK_SIZE_NX150(ASEntry, 0x18);

    // aitree_variable at offset 0x38
    void* mWizzrobeMagicWeatherUnit_a{};
    // static_param at offset 0x40
    const float* mRiseLength_s{};
    // static_param at offset 0x48
    const float* mTimer_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    ActorTimer mTimer;
    // 0x70: the height the Wizzrobe rises to.
    f32 mRiseHeight = 0.0f;
    // 0x74: the radius used to place the magic spawn position; -1 when unset.
    f32 mMagicRadius = -1.0f;
    // 0x78
    WizzrobeMagicWeatherUnit* mWizzrobeMagicWeatherUnit{};
};
KSYS_CHECK_SIZE_NX150(WizzrobeWeatherMagic, 0x80);

}  // namespace uking::ai
