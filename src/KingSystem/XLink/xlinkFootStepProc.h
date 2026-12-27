#pragma once

#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/Reaction/actReactionTypes.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::xlink {

/// Processes the actor's foot contact events and emits the corresponding sounds and reactions.
class FootStepProc {
public:
    FootStepProc();
    virtual ~FootStepProc();

    void setSilenced(bool silenced) { mFlags.change(Flag::Silenced, silenced); }

private:
    enum class Flag : u16 {
        OverrideKey = 1 << 0,
        OverrideReaction = 1 << 2,
        Silenced = 1 << 4,
        UseBoneVelocity = 1 << 8,
    };

    /* 0x08 */ act::Actor* mActor{};
    /* 0x10 */ u8 mNumFeet{};
    /* 0x12 */ u16 mOverrideDuration{};
    /* 0x14 */ u8 mMinFootInterval;
    /* 0x15 */ u8 mMinSoundInterval{};
    /* 0x16 */ sead::BitFlag16 mConfigFlags;
    /* 0x18 */ sead::BitFlag16 mGrassFlags;
    /* 0x1a */ sead::BitFlag16 mPreviousContactMask;
    /* 0x1c */ sead::TypedBitFlag<Flag> mFlags;
    /// One counter per foot, followed by a shared counter for sound emission.
    /* 0x20 */ sead::Buffer<u8> mFramesSinceStep;
    /* 0x30 */ f32 mMaxDistance{-1.0f};
    /* 0x34 */ reaction::ReactionType mDefaultReaction{reaction::ReactionType::Default};
    /* 0x38 */ const u32* mFootReactionIds{};
    /* 0x40 */ const char* mSoundKey{};
    /* 0x48 */ const char* const* mFootSoundKeys{};
    /* 0x50 */ reaction::ReactionType mOverrideReaction{reaction::ReactionType::Default};
    /* 0x54 */ f32 mOverrideScale{};
    /* 0x58 */ sead::FixedSafeString<32> mOverrideKey;
    /* 0x90 */ const char* const* mFootBoneNames{};
    /* 0x98 */ const char* const* mAltFootBoneNames{};
    /* 0xa0 */ sead::Buffer<gsys::BoneAccessKeyEx> mRayStartBones;
    /* 0xb0 */ sead::Buffer<gsys::BoneAccessKeyEx> mRayEndBones;
    /* 0xc0 */ gsys::BoneAccessKeyEx* mVelocityBone{};
    /* 0xc8 */ f32 mGrassHeight;
    /* 0xcc */ f32 mHeightAboveGround;
    /* 0xd0 */ sead::Vector3f mLastBonePos;
    /* 0xdc */ sead::Vector3f mBoneVelocity;
};
KSYS_CHECK_SIZE_NX150(FootStepProc, 0xe8);

}  // namespace ksys::xlink
