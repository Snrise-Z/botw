#pragma once

#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Actor that carries a weapon that may or may not be equipped by another actor.
class OptionalWeapon : public Actor {
    SEAD_RTTI_OVERRIDE(OptionalWeapon, Actor)
public:
    explicit OptionalWeapon(const BaseProc::CreateArg& arg);
    ~OptionalWeapon() override;

    static OptionalWeapon* construct(const BaseProc::CreateArg& arg, sead::Heap* heap);

private:
    /* 0x83c */ u16 _83c = 0;
    /* 0x83e */ u8 _83e = 0;

public:
    /// The actor that this optional weapon is attached to; used as its model bind parent.
    /* 0x840 */ BaseProcLink mParentLink;

private:
    /* 0x850 */ BaseProcLink _850;
    /* 0x860 */ sead::FixedSafeString<32> _860;
    /* 0x898 */ sead::CriticalSection _898;
    /* 0x8d8 */ BaseProcLink _8d8;
    /* 0x8e8 */ BaseProcLink _8e8;
    /* 0x8f8 */ u8 _8f8 = 0xff;
    /* 0x900 */ sead::FixedSafeString<32> _900;
    /* 0x938 */ u64 _938 = 0;
    /* 0x940 */ u32 _940 = 0;
    /* 0x944 */ f32 _944 = 1.0f;
    /* 0x948 */ u32 _948 = 0;
    /* 0x94c */ u8 _94c = 0;
    /* 0x950 */ sead::CriticalSection _950;
    /* 0x990 */ u32 _990 = 0;
    /* 0x994 */ u16 _994 = 0;
};
KSYS_CHECK_SIZE_NX150(OptionalWeapon, 0x998);

}  // namespace ksys::act
