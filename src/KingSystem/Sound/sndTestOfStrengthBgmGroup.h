#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/Sound/sndBgmGroup.h"

namespace ksys::snd {

class TestOfStrengthBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(TestOfStrengthBgmGroup, BgmGroup)
public:
    TestOfStrengthBgmGroup();
    ~TestOfStrengthBgmGroup() override;

    void init(sead::Heap* heap) override;
    void calc() override;
    void start(f32 fade_sec) override;
    void stop(f32 fade_sec) override;

    /// Select between the normal and reward players before the group first starts.
    void setUseRewardBgm(bool use_reward);

private:
    bool mStarted = false;
    bool mUseRewardBgm = false;
    bool mCanSelectBgm = true;
    sead::Delegate1<TestOfStrengthBgmGroup, Bgm*> mOnAdd;
};
KSYS_CHECK_SIZE_NX150(TestOfStrengthBgmGroup, 0xb8);

TestOfStrengthBgmGroup* getTestOfStrengthBgmGroup();

}  // namespace ksys::snd
