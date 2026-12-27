#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class OcclusionQueryCylinder;
}

namespace ksys::act {

class Actor;

class LodState {
public:
    LodState(sead::Heap* heap, sead::BitFlag32 flags, Actor* actor, int disable_calc_skip_frame,
             float draw_distance);
    virtual ~LodState();

    /// The actor's LOD flags.
    sead::BitFlag32& getFlags10() { return mFlags10; }

    sead::BitFlag64& getFlags8() { return mFlags8; }

    sead::BitFlag16& getFlags26() { return mFlags26; }

    void setOcclusionCullingEnabled(bool enabled) { mFlags14.change(0x2000000, enabled); }

    /// Offset added to the frame delta used to update the actor's timers.
    float getTimeScale() const { return mTimeScale; }

    /// LOD levels; used for the debug level name and to tweak the update rate.
    enum class LodLevel : u32 {
        Near,
        Front,
        Outside,
        Far,
        Hide,
        OutSideFar,
    };

    /// The actor's current LOD level.
    LodLevel getLodLevel() const { return mLodLevel; }

    /// Clears the reduced update rate flag and resets the unload timer, so that the actor is
    /// updated at the normal rate again.
    void resetUnloadTimer();

private:
    void initFlags();

    /* 0x08 */ sead::BitFlag64 mFlags8;
    /* 0x10 */ sead::BitFlag32 mFlags10;
    /* 0x14 */ sead::BitFlag32 mFlags14;
    /* 0x18 */ sead::BitFlag32 mFlags18;
    /* 0x1c */ LodLevel mLodLevel = LodLevel::Hide;
    /* 0x20 */ u32 mActorType = 9;
    /* 0x24 */ u8 mIsNpcLike = 0xff;
    /* 0x25 */ u8 mSavedIsNpcLike;
    /* 0x26 */ sead::BitFlag16 mFlags26;
    /* 0x28 */ float mCalcRate = 1.0;
    /* 0x30 */ Actor* mActor = nullptr;
    /* 0x38 */ OcclusionQueryCylinder* mOcclusionQueryCylinder = nullptr;
    /* 0x40 */ float mTimeScale = 0.0;
    /* 0x44 */ float mDrawDistance = 0.0;
    /* 0x48 */ float mMaxDistance = 0.0;
    /* 0x4c */ float mDistanceScale = 1.0;
    /* 0x50 */ float mDrawDistanceScale = 1.0;
    /* 0x54 */ float mDispDistance = 0.0;
    /// If non-negative, used instead of the normal calc rate.
    /* 0x58 */ float mCalcRateOverride = -1.0;
    /* 0x5c */ int mDisableCalcSkipFrame = 0;
    /* 0x60 */ u32 mUnloadTimer = 0;
    /* 0x64 */ int mUpdateCounter = -3;
    /* 0x68 */ float mUpdateRate;
    /* 0x6c */ float mUpdateDistanceSq;
    /* 0x70 */ u32 mUpdateInterval;
    /* 0x74 */ float mSpecialDistance;
    /* 0x78 */ float mPlatformDistance = 0.0;
};
KSYS_CHECK_SIZE_NX150(LodState, 0x80);

}  // namespace ksys::act
