#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessHearingSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSenseSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class AwarenessInstance {
public:
    AwarenessInstance();
    virtual ~AwarenessInstance();

    void calcForEvent();
    void calc();
    void calc2();

    /// Enables the awareness instance and registers it with the awareness system.
    bool enable();
    /// Disables the awareness instance and unregisters it from the awareness system.
    void disable();
    void sleep();

    /// Removes @a filter from the list of filters that are active for this instance.
    void removeFilter(AwarenessFilter* filter);

    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }

    /// Returns the sensor at the given index (sight, hearing, sense or worry).
    AwarenessSensor* getSensor(s32 index) const {
        return reinterpret_cast<AwarenessSensor* const*>(&mSightSensor)[index];
    }

    /// Returns whether any of the awareness sensors is enabled.
    bool hasAnySensorEnabled() const;

    /// Enables the sensor at the given index (sight, hearing, sense or worry), registering the
    /// instance with the awareness system if it is not registered yet.
    bool enableSensor(s32 index);

    /// Disables the sensor at the given index, deregistering the instance from the awareness
    /// system if no sensor remains enabled.
    void disableSensor(s32 index);

    /// Applies a sensor's parameters and updates the instance's detection range on success.
    bool setSensorParam(const AwarenessSensorParam* param, s32 index);

    /// Sets the range scale applied to every awareness sensor.
    void setSensorScale(f32 scale);
    /// Sets the range scale of the sensor at the given index (sight, hearing, sense or worry).
    void setSensorScale(s32 index, f32 scale);
    /// Returns the range scale of the sensor at the given index (sight, hearing, sense or worry).
    f32 getSensorScale(s32 index) const;

    // FIXME: name
    struct Bone {
        /* 0x00 */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
        /* 0x30 */ gsys::BoneAccessKeyEx mKey;
        /* 0x68 */ bool mValid{};
    };

    /* 0x08 */ AwarenessSourcePool mSourcePool;
    /* 0x28 */ BaseProcLink mProcLink;
    /* 0x38 */ Bone mBones[4];
    /* 0x1f8 */ gsys::BoneAccessKeyEx mBodyKey;
    /* 0x230 */ sead::Matrix34f mBodyMtx;
    /// A source the instance has noticed, identified by its sensor and the index of the source
    /// in that sensor's pool.
    struct NoticedSource {
        /* 0x00 */ u32 mSensor;
        /* 0x04 */ u32 mSourceIndex;
    };

    /* 0x260 */ AwarenessSightSensor* mSightSensor{};
    /* 0x268 */ AwarenessHearingSensor* mHearingSensor{};
    /* 0x270 */ AwarenessSenseSensor* mSenseSensor{};
    /* 0x278 */ AwarenessWorrySensor* mWorrySensor{};
    /* 0x280 */ sead::Buffer<NoticedSource> mNoticedSources;
    /* 0x290 */ sead::FixedSafeString<32> mName;
    /* 0x2c8 */ sead::Vector3f mSightPosition = sead::Vector3f::zero;
    /* 0x2d4 */ sead::Vector3f mHearingPosition = sead::Vector3f::zero;
    /// The actor this awareness instance belongs to.
    /* 0x2e0 */ Actor* mOwner{};
    /// Filters that decide which sources may be registered with this instance.
    /* 0x2e8 */ AwarenessFilter* mFilters{};
    /* 0x2f0 */ f32 mInterestLv1Radius{5.0f};
    /* 0x2f4 */ f32 mSystemRadius{};
    /* 0x2f8 */ f32 mDetectionRange{};
    /* 0x2fc */ f32 mRotateAngle{};
    /// Highest notice level of any of the noticed sources; -1 when there is none.
    /* 0x300 */ u32 mMaxNoticeLevel{};
    /* 0x304 */ s32 mMaxNoticeSensor{-1};
    /* 0x308 */ s32 mNumNoticedSources;
    /* 0x30c */ s32 mBaseDir{};
    /* 0x310 */ s32 mUpDir{6};
    /* 0x314 */ s32 mContactPointNum{};
    /// Filter flags looked up from the awareness target tables. Both members of each pair are
    /// initialised from the same lookup.
    /* 0x318 */ u32 mTerrorFilterMask{};
    /* 0x31c */ u32 mTerrorFilterMaskCopy{};
    /* 0x320 */ u32 mSensorFilterMask{};
    /* 0x324 */ u32 mSensorFilterMaskCopy{};
    /* 0x328 */ s32 mSightFilterMask{-1};
    /* 0x32c */ u32 mInvalidateWeatherMask{};
    /* 0x330 */ u32 mSourceFilterFlags{};
    /* 0x334 */ s8 mEventFlags{};
    /* 0x335 */ u8 mIsBindPos{};
    /* 0x336 */ u8 mIsBindRot{};
    /* 0x337 */ bool mEnabled{};
    /* 0x338 */ u8 _338{};

private:
    /// Releases all resources owned by the instance. Called by the destructor.
    bool finalize();
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);
KSYS_CHECK_SIZE_NX150(AwarenessInstance::NoticedSource, 0x8);

}  // namespace ksys::act
