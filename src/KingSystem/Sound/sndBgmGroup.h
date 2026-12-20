#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

/// Manages the BGM instances that belong to one BGM group.
// FIXME: incomplete. Only the parts needed by the Kokko event BGM are modelled.
class BgmGroup {
public:
    /// Enables or disables the group's BGM instance.
    /// The body (0x7100ffbea8) has not been decompiled yet; only its signature is known.
    void setBgmEnabled(bool enabled);
};

class TutorialDungeonBgmGroup;

/// 0x7100ffda7c: returns the tutorial dungeon's BGM group, if any.
TutorialDungeonBgmGroup* getTutorialDungeonBgmGroup();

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

}  // namespace ksys::snd
