#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/Sound/sndBgmGroup.h"

namespace ksys::snd {

class GanonGrudgeBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(GanonGrudgeBgmGroup, BgmGroup)
public:
    explicit GanonGrudgeBgmGroup(BgmGroupType type);
    ~GanonGrudgeBgmGroup() override;

    void init(sead::Heap* heap) override;
    void calc() override;
    void start(f32 fade_sec) override;
    void stop(f32 fade_sec) override;

private:
    /// The group's order differs from world::RemainsType for Fire and Electric.
    enum class Remains { Wind, Fire, Electric, Water };

    bool mStarted = false;
    Remains mRemains = Remains::Wind;
    sead::Delegate1<GanonGrudgeBgmGroup, Bgm*> mOnAdd;
};
KSYS_CHECK_SIZE_NX150(GanonGrudgeBgmGroup, 0xb8);

}  // namespace ksys::snd
