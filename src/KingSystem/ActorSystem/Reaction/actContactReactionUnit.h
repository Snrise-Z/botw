#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/Reaction/actContactReactionUnitBaseMaybe.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::reaction {

/// A single contact reaction unit: the material and state that an actor uses when it
/// comes into contact with something.
class ContactReactionUnit : public ContactReactionUnitBaseMaybe {
    SEAD_RTTI_OVERRIDE(ContactReactionUnit, ContactReactionUnitBaseMaybe)
public:
    explicit ContactReactionUnit(const CreateArg& arg);
    ~ContactReactionUnit() override;

private:
    /* 0x14 */ u32 _14 = 0;
    /* 0x18 */ u32 _18 = 0;
    /* 0x20 */ void* _20 = nullptr;
    /* 0x28 */ u32 _28 = 0;
    /* 0x30 */ void* _30 = nullptr;
    /* 0x38 */ u32 _38 = 0;
    /* 0x3c */ u32 _3c;
    /* 0x40 */ sead::Vector3f _40 = sead::Vector3f::zero;
    /* 0x4c */ sead::Vector3f _4c = sead::Vector3f::zero;
    /* 0x58 */ phys::MaterialMask mMaterialMask;
    /* 0x70 */ u32 _70 = 0;
    /* 0x74 */ f32 _74 = 0.0f;
    /* 0x78 */ u16 _78 = 0;
    /* 0x7a */ s16 _7a = 0;
    /* 0x7c */ u32 _7c = 0;
    /* 0x80 */ u32 _80 = 0;
    /* 0x84 */ u32 _84 = 0;
    /* 0x88 */ sead::BitFlag16 mFlags;
    /* 0x8a */ u8 _8a = 0;
    /* 0x8b */ s8 _8b = 0;
    /* 0x8c */ s8 _8c = 0;
    /* 0x8d */ s8 _8d = 0;
    /* 0x8e */ s8 _8e = 0;
    /* 0x8f */ s8 _8f = 0;
    /* 0x90 */ s8 _90 = 0;
    /* 0x94 */ u32 _94 = 0;
    /* 0x98 */ u32 _98 = 0;
    /* 0x9c */ u32 _9c = 0;
    /* 0xa0 */ f32 _a0 = 0.0f;
    /* 0xa4 */ f32 _a4 = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ContactReactionUnit, 0xa8);

}  // namespace ksys::reaction
