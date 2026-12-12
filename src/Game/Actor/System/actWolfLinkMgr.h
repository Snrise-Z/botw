#pragma once

#include <cmath>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class WolfLinkMgr {
    WolfLinkMgr() : mReinitSlot(this, &WolfLinkMgr::init_) {}
    SEAD_SINGLETON_DISPOSER(WolfLinkMgr)

public:
    virtual ~WolfLinkMgr();

    void init_(ksys::gdt::Manager::ReinitEvent* event);

private:
    ksys::act::BaseProcLink mProcLink;                                    // 0x28
    ksys::act::BaseProcHandle mProcHandle;                                // 0x38
    sead::Vector3f mPosition = {NAN, NAN, NAN};                           // 0x48
    sead::Vector3f mRotation = {NAN, NAN, NAN};                           // 0x54
    s32 mState = 0;                                                       // 0x60
    u8 mFlags = 0;                                                        // 0x64
    u32 _68 = -1;                                                         // 0x68
    u32 _6c = -1;                                                         // 0x6c
    u64 _70 = 0;                                                          // 0x70
    u64 _78 = 0;                                                          // 0x78
    ksys::act::BaseProc* mProc = nullptr;                                 // 0x80
    ksys::gdt::Manager::ReinitSignal::Slot mReinitSlot;                   // 0x88
    ksys::gdt::FlagHandle mWolfLinkLifeFlag = ksys::gdt::InvalidHandle;   // 0xf8
    ksys::gdt::FlagHandle mWolfLinkPosFlag = ksys::gdt::InvalidHandle;    // 0xfc
    ksys::gdt::FlagHandle mWolfLinkStateFlag = ksys::gdt::InvalidHandle;  // 0x100
    ksys::gdt::FlagHandle mWolfLinkBoolFlag = ksys::gdt::InvalidHandle;   // 0x104
};
KSYS_CHECK_SIZE_NX150(WolfLinkMgr, 0x108);

}  // namespace uking
