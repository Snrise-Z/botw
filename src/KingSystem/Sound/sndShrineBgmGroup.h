#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/Sound/sndBgmGroup.h"

namespace ksys::snd {

class ShrineBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(ShrineBgmGroup, BgmGroup)
public:
    explicit ShrineBgmGroup(BgmGroupType type);
    ~ShrineBgmGroup() override;

    void init(sead::Heap* heap) override;
    void calc() override;
    void start(f32 fade_sec) override;
    void stop(f32 fade_sec) override;

private:
    bool mStarted = false;
    bool mUseRewardBgm;
    sead::Delegate1<ShrineBgmGroup, Bgm*> mOnAdd;
};
KSYS_CHECK_SIZE_NX150(ShrineBgmGroup, 0xb8);

}  // namespace ksys::snd
