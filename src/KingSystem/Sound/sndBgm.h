#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/GameData/gdtFlagHandle.h"

namespace ksys::snd {

class BgmFadeSLinkUser;

/// Argument used to construct a Bgm instance.
struct BgmArg {
    u32 type;          // 0x00
    u32 _4;            // 0x04
    sead::Heap* heap;  // 0x08
};

// FIXME: incomplete. Only the members needed to construct SilenceBgm are modelled.
class Bgm {
public:
    SEAD_RTTI_BASE(Bgm)
    Bgm() = default;
    virtual ~Bgm() = default;

protected:
    bool _8;                          // 0x08
    u32 mType;                        // 0x0c
    BgmFadeSLinkUser* mBgmSilencer;   // 0x10
    BgmFadeSLinkUser* mBgmSilencerS;  // 0x18
    bool _20;                         // 0x20
    gdt::FlagHandle mFlagHandle;      // 0x24
    u8 _28[0x14];                     // 0x28

public:
    // 0x3c: set to true when the occlusion level is at its maximum.
    bool mOccluded;
};

/// Bgm that silences other music while special (e.g. "animal master") music plays.
class SilenceBgm : public Bgm {
public:
    SEAD_RTTI_OVERRIDE(SilenceBgm, Bgm)

    explicit SilenceBgm(const BgmArg& arg);

private:
    void init(const BgmArg& arg);
};

/// 0x7100ffdc80: returns the currently playing Bgm, if any.
Bgm* getBgm();

}  // namespace ksys::snd
