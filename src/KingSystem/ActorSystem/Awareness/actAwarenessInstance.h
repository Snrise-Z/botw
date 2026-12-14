#pragma once

#include <basis/seadTypes.h>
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

    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }

    /// Returns the sensor at the given index (sight, hearing, sense or worry).
    AwarenessSensor* getSensor(s32 index) const {
        return reinterpret_cast<AwarenessSensor* const*>(&mSightSensor)[index];
    }

    /// Returns whether any of the awareness sensors is enabled.
    bool hasAnySensorEnabled() const;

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
    /* 0x260 */ AwarenessSightSensor* mSightSensor{};
    /* 0x268 */ AwarenessHearingSensor* mHearingSensor{};
    /* 0x270 */ AwarenessSenseSensor* mSenseSensor{};
    /* 0x278 */ AwarenessWorrySensor* mWorrySensor{};
    /* 0x280 */ u32 mLinkCount{};
    /* 0x288 */ void* mLinks{};
    /* 0x290 */ sead::FixedSafeString<32> mName;
    /* 0x2c8 */ sead::Vector3f mSightPosition = sead::Vector3f::zero;
    /* 0x2d4 */ sead::Vector3f mHearingPosition = sead::Vector3f::zero;
    /* 0x2e0 */ void* _2e0{};
    /* 0x2e8 */ void* _2e8{};
    /* 0x2f0 */ f32 _2f0{5.0f};
    /* 0x2f4 */ f32 _2f4{};
    /* 0x2f8 */ f32 _2f8{};
    /* 0x2fc */ u32 _2fc{};
    /* 0x300 */ u32 _300{};
    /* 0x304 */ s32 _304{-1};
    /* 0x308 */ s32 _308{};
    /* 0x30c */ s32 _30c{};
    /* 0x310 */ s32 _310{6};
    /* 0x314 */ s32 _314{};
    /* 0x318 */ u32 _318{};
    /* 0x31c */ u32 _31c{};
    /* 0x320 */ u32 _320{};
    /* 0x324 */ u32 _324{};
    /* 0x328 */ s32 _328{-1};
    /* 0x32c */ s32 _32c{};
    /* 0x330 */ u8 _330{};
    /* 0x331 */ u8 _331{};
    /* 0x332 */ u8 _332{};
    /* 0x333 */ u8 _333{};
    /* 0x334 */ s8 mEventFlags{};
    /* 0x335 */ u8 _335{};
    /* 0x336 */ u8 _336{};
    /* 0x337 */ bool mEnabled{};
    /* 0x338 */ u32 _338{};

private:
    /// Releases all resources owned by the instance. Called by the destructor.
    bool finalize();
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);

}  // namespace ksys::act
