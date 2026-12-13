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

    sead::BitFlag16& getFlags26() { return mFlags26; }

    /// Offset added to the frame delta used to update the actor's timers.
    float getTimeScale() const { return mTimeScale; }

private:
    void initFlags();

    sead::BitFlag64 mFlags8;
    sead::BitFlag32 mFlags10;
    sead::BitFlag32 mFlags14;
    sead::BitFlag32 mFlags18;
    u32 _1c = 4;
    u32 mActorType = 9;
    u8 mIsNpcLike = 0xff;
    u8 mSavedIsNpcLike;
    sead::BitFlag16 mFlags26;
    float mCalcRate = 1.0;
    Actor* mActor = nullptr;
    OcclusionQueryCylinder* mOcclusionQueryCylinder = nullptr;
    float mTimeScale = 0.0;
    float mDrawDistance = 0.0;
    float _48 = 0.0;
    float mDistanceScale = 1.0;
    float mDrawDistanceScale = 1.0;
    float mDispDistance = 0.0;
    float _58 = -1.0;
    int mDisableCalcSkipFrame = 0;
    u32 mUnloadTimer = 0;
    int mUpdateCounter = -3;
    float mUpdateRate;
    float mUpdateDistanceSq;
    u32 mUpdateInterval;
    float mSpecialDistance;
    float mPlatformDistance = 0.0;
};
KSYS_CHECK_SIZE_NX150(LodState, 0x80);

}  // namespace ksys::act
