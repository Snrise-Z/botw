#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadDelegate.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::phys {
class SystemGroupHandler;
}  // namespace ksys::phys

namespace uking {

/// Approximates @p value as a fraction. The low word holds the numerator and the high word holds
/// the denominator.
u64 approximateFloatAsFraction(f32 value);

/// Registers (or unregisters, when @p delegate is null) the cog wheel state handler.
void setGearMgrDelegate(sead::Delegate<class GearMgr>* delegate);

/// Manages the cog wheels and dungeon rotation actors of the Final Trial (DLC).
class GearMgr {
    SEAD_SINGLETON_DISPOSER(GearMgr)

    GearMgr();
    virtual ~GearMgr();

public:
    static constexpr u32 cEntryCount = 128;

    /// A registered gear/rotation actor.
    struct Entry {
        Entry() { reset(); }
        ~Entry() { reset(); }

        void reset() {
            mLink.reset();
            mUseSystemGroupHandler = true;
            mUserData = nullptr;
        }

        ksys::act::BaseProcLink mLink;  // 0x00
        bool mUseSystemGroupHandler;    // 0x10
        void* mUserData;                // 0x18
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x20);

    void init();
    void finalize();

    /// Runs the cog wheel state machine; invoked every frame through the registered delegate.
    void updateCogWheelState();
    void updateRotation();

    void postCalc();

    bool isActorRegistered(ksys::act::Actor* actor) const;
    void registerRotationSpeed(f32 speed);
    void registerActorLink(const ksys::act::BaseProcLink& link, bool use_system_group_handler);
    void registerActor(ksys::act::Actor* actor, bool use_system_group_handler);
    void resetEntry(Entry* entry);
    void unregisterActor(ksys::act::Actor* actor);
    void requestRegisterActor(ksys::act::Actor* actor, bool use_system_group_handler);
    void cancelRegisterRequest(ksys::act::Actor* actor);

    void setStopped(bool stopped);
    void setDirection(bool direction);
    void requestDirectionChangeVibration();
    bool requestMinRotationRate(f32 rate);
    void setRotationSpeed(f32 speed);
    bool requestUpdate();

    s32 getDirection() const { return mDirection; }
    s32 getRequestedDirection() const { return mRequestedDirection; }
    u32 getGlobalFlags() const { return mGlobalFlags; }
    u32 getFlags(s32 direction) const { return mFlags[direction]; }
    u32 getRequestFlags(s32 direction) const { return mRequestFlags[direction]; }
    f32 getAngle() const { return mAngle; }
    f32 getPrevAngle() const { return mPrevAngle; }
    f32 getNextAngle() const { return mNextAngle; }
    f32 getRotationSpeed() const { return mRotationSpeed; }
    f32 getCogWheelState() const { return mCogWheelState; }

private:
    void postCalc_();

    s32 mDirection = 0;                                             // 0x28
    s32 mRequestedDirection = 0;                                    // 0x2c
    Entry mEntries[cEntryCount];                                    // 0x30
    Entry mCurrentEntry;                                            // 0x1030
    ksys::phys::SystemGroupHandler* mSystemGroupHandler = nullptr;  // 0x1050
    mutable sead::CriticalSection mCS;                              // 0x1058
    f32 mAngle = 0.0f;                                              // 0x1098
    f32 mPrevAngle = 0.0f;                                          // 0x109c
    f32 mNextAngle = 0.0f;                                          // 0x10a0
    u32 mGlobalFlags = 0;                                           // 0x10a4
    u32 mFlags[2] = {0, 0};                                         // 0x10a8
    u32 mRequestFlags[2] = {0, 0};                                  // 0x10b0
    f32 mRotationRates[2] = {1.0f, 1.0f};                           // 0x10b8
    f32 mCogWheelState = 0.0f;                                      // 0x10c0
    f32 mRotationSpeed = 0.0f;                                      // 0x10c4
    f32 mMaxRotationRate = 1.0f;                                    // 0x10c8
    f32 mRotationDelta = 0.0f;                                      // 0x10cc
    ksys::Timer mTimer;                                             // 0x10d0
    bool mStopped = false;                                          // 0x10dc
    bool mPlayedVibration = false;                                  // 0x10dd
    sead::Delegate<GearMgr> mDelegate;                              // 0x10e0
    f32 mDampRate = 0.5f;                                           // 0x1100
    f32 mDampedValue = 0.0f;                                        // 0x1104
};
KSYS_CHECK_SIZE_NX150(GearMgr, 0x1108);

}  // namespace uking
