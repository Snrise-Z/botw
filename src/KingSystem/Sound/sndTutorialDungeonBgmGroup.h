#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/Sound/sndBgmGroup.h"

namespace ksys::snd {

/// The BGM group used inside the tutorial dungeon (the Great Plateau combat tutorial).
class TutorialDungeonBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(TutorialDungeonBgmGroup, BgmGroup)
public:
    TutorialDungeonBgmGroup();
    ~TutorialDungeonBgmGroup() override;

    void init(sead::Heap* heap) override;
    void calc() override;
    void start(f32 fade_sec) override;
    void stop(f32 fade_sec) override;

    /// Bodies (0x7100ffc7f4, 0x7100ffc894, 0x7100ffc934) have not been decompiled yet; only
    /// their signatures are known.
    void setState1();
    void setState2();
    void setState3();

private:
    bool mStarted = false;
    sead::Delegate1<TutorialDungeonBgmGroup, Bgm*> mOnAdd;
};
KSYS_CHECK_SIZE_NX150(TutorialDungeonBgmGroup, 0xb8);

/// 0x7100ffda7c: returns the tutorial dungeon's BGM group, if any.
TutorialDungeonBgmGroup* getTutorialDungeonBgmGroup();

}  // namespace ksys::snd
