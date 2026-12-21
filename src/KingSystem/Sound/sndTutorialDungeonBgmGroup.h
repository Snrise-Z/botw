#pragma once

#include "KingSystem/Sound/sndBgmGroup.h"

namespace ksys::snd {

/// The BGM group used inside the tutorial dungeon (the Great Plateau combat tutorial).
// FIXME: incomplete. Only the state setters needed by GuardianMiniPracticeFlagSet are modelled.
class TutorialDungeonBgmGroup : public BgmGroup {
public:
    /// Bodies (0x7100ffc7f4, 0x7100ffc894, 0x7100ffc934) have not been decompiled yet; only
    /// their signatures are known.
    void setState1();
    void setState2();
    void setState3();
};

/// 0x7100ffda7c: returns the tutorial dungeon's BGM group, if any.
TutorialDungeonBgmGroup* getTutorialDungeonBgmGroup();

}  // namespace ksys::snd
