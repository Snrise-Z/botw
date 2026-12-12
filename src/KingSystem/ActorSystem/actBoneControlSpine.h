#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class BoneControlSpine {
public:
    explicit BoneControlSpine(Actor* actor);

private:
    /* 0x00 */ Actor* mActor;
    /* 0x08 */ sead::Vector3f mVec = sead::Vector3f::zero;
    /* 0x14 */ u32 _14;
    /* 0x18 */ s32 mNumBoneHandles = 0;
    /* 0x20 */ void* mBoneHandles = nullptr;
    /* 0x28 */ u32 _28 = 0;
    /* 0x30 */ gsys::BoneAccessKeyEx mKey;
    /* 0x68 */ sead::Vector3f _68 = sead::Vector3f::zero;
    /* 0x74 */ sead::Vector3f _74 = sead::Vector3f::zero;
    /* 0x80 */ sead::Vector3f _80 = sead::Vector3f::zero;
    /* 0x8c */ u16 _8c = 0;
    /* 0x90 */ f32 _90 = 0;
    /* 0x94 */ f32 _94 = 0;
    /* 0x98 */ f32 _98 = 0;
    /* 0x9c */ f32 _9c = 0;
    /* 0xa0 */ f32 _a0 = 0;
    /* 0xa4 */ f32 _a4 = 0;
    /* 0xa8 */ f32 _a8 = 0;
    /* 0xac */ f32 _ac = 0;
    /* 0xb0 */ f32 _b0 = 0;
    /* 0xb4 */ f32 _b4 = 0;
    /* 0xb8 */ f32 _b8 = 0;
    /* 0xbc */ f32 _bc = 0;
    /* 0xc0 */ f32 _c0 = 0;
    /* 0xc4 */ f32 _c4 = 0;
    /* 0xc8 */ f32 _c8 = 0;
    /* 0xcc */ f32 _cc = 0;
    /* 0xd0 */ f32 _d0 = 1.0f;
    /* 0xd4 */ u32 _d4 = 0;
};
KSYS_CHECK_SIZE_NX150(BoneControlSpine, 0xd8);

}  // namespace ksys::act
