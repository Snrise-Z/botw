#include "Game/GearMgr.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadScopedLock.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/XLink/XLink.h"
#include "KingSystem/ksys.h"

namespace uking {

// NON_MATCHING: the compiler keeps the two rational bounds in stack memory and updates the
// selected bound through a pointer instead of keeping both unpacked scalars and packed copies in
// registers; the search, the exit conditions and the returned fraction are identical.
FloatFraction approximateFloatAsFraction(f32 value) {
    if (value < 0.0f) {
        FloatFraction fraction = approximateFloatAsFraction(-value);
        fraction.numerator = -fraction.numerator;
        return fraction;
    }

    // Bounds for the Stern-Brocot search: lo = 0/1, hi = 1/0.
    FloatFraction lo{0, 1};
    FloatFraction hi{1, 0};
    f32 lo_error;
    f32 hi_error;
    for (;;) {
        const s32 numerator = lo.numerator + hi.numerator;
        const s32 denominator = lo.denominator + hi.denominator;

        const f32 mediant_value = static_cast<f32>(numerator) / static_cast<f32>(denominator);
        if (mediant_value < value)
            lo = FloatFraction{numerator, denominator};
        else
            hi = FloatFraction{numerator, denominator};

        lo_error = sead::Mathf::abs(value - static_cast<f32>(lo.numerator) /
                                                static_cast<f32>(lo.denominator));
        hi_error = sead::Mathf::abs(value - static_cast<f32>(hi.numerator) /
                                                static_cast<f32>(hi.denominator));

        if (denominator > 1000u || numerator > 1000u || lo_error < 1e-4f || hi_error < 1e-4f)
            break;
    }

    return lo_error < hi_error ? lo : hi;
}

SEAD_SINGLETON_DISPOSER_IMPL(GearMgr)

namespace {
/// Whether rotation is advanced with the physics time step instead of the frame delta.
/// Marked volatile because the original code loads it at runtime rather than folding it in.
volatile bool sUsePhysicsTimeStep = false;
/// Number of seconds to keep a direction locked after a direction change.
volatile f32 sDirectionChangeTime = 12.0f;
}  // namespace

// NON_MATCHING: deals with the member array in a different order; the initialization logic is
// otherwise identical.
GearMgr::GearMgr() : mDelegate(this, &GearMgr::updateCogWheelState) {
    for (u32 i = 0; i < cEntryCount; ++i)
        mEntries[i].reset();

    mCurrentEntry.reset();
}

// NON_MATCHING: deals with the member array in a different order; the cleanup logic is
// otherwise identical.
GearMgr::~GearMgr() {
    mDirection = 0;
    mRequestedDirection = 0;

    for (u32 i = 0; i < cEntryCount; ++i)
        mEntries[i].reset();

    mCurrentEntry.reset();

    mGlobalFlags = 0;
    mCogWheelState = 0.0f;
    mRotationSpeed = 0.0f;
    mSystemGroupHandler = nullptr;
    mMaxRotationRate = 1.0f;
    mRotationDelta = 0.0f;
    mStopped = false;
    mPlayedVibration = false;

    mFlags[0] = 0;
    mFlags[1] = 0;
    mRequestFlags[0] = 0;
    mRequestFlags[1] = 0;
    mRotationRates[0] = 1.0f;
    mRotationRates[1] = 1.0f;
    mNextAngle = 0.0f;
    mAngle = 0.0f;
    mPrevAngle = 0.0f;
}

// NON_MATCHING: the compiler merges the two adjacent boolean stores into one halfword store.
void GearMgr::init() {
    mDirection = 0;
    mRequestedDirection = 0;

    for (u32 i = 0; i < cEntryCount; ++i)
        mEntries[i].reset();

    mCurrentEntry.reset();

    mGlobalFlags = 0;
    mCogWheelState = 0.0f;
    mRotationSpeed = 0.0f;
    mSystemGroupHandler = nullptr;

    mMaxRotationRate = 1.0f;
    mRotationDelta = 0.0f;
    mStopped = false;
    mPlayedVibration = false;

    mFlags[0] = 0;
    mFlags[1] = 0;
    mRequestFlags[0] = 0;
    mRequestFlags[1] = 0;
    mRotationRates[0] = 1.0f;
    mRotationRates[1] = 1.0f;
    mNextAngle = 0.0f;
    mAngle = 0.0f;
    mPrevAngle = 0.0f;

    mSystemGroupHandler =
        ksys::phys::System::instance()->addSystemGroupHandler(ksys::phys::ContactLayerType::Entity);
    setGearMgrDelegate(&mDelegate);

    if (ksys::gdt::getFlag_Used_App_FinalTrial()) {
        mGlobalFlags = (mGlobalFlags & ~0x28u) | 0x8;
        const u32 value = mFlags[0] | 1;
        mFlags[0] = value;
        mFlags[1] = value;
        mRequestFlags[0] = value;
        mRequestFlags[1] = value;
    }
}

void GearMgr::finalize() {
    setGearMgrDelegate(nullptr);

    for (u32 i = 0; i < cEntryCount; ++i)
        mEntries[i].reset();

    ksys::phys::System::instance()->removeSystemGroupHandler(mSystemGroupHandler);
    mSystemGroupHandler = nullptr;
}

void GearMgr::postCalc() {
    postCalc_();
}

bool GearMgr::isActorRegistered(ksys::act::Actor* actor) const {
    if (!actor)
        return false;

    mCS.lock();
    for (u32 i = 0; i < cEntryCount; ++i) {
        if (mEntries[i].mLink.hasProc() && mEntries[i].mLink.hasProcById(actor)) {
            mCS.unlock();
            return true;
        }
    }
    mCS.unlock();
    return false;
}

// NON_MATCHING: instruction scheduling differs; the computation is identical.
void GearMgr::registerRotationSpeed(f32 speed) {
    const FloatFraction fraction = approximateFloatAsFraction(speed > 0.0f ? 1.0f / speed : 0.0f);
    const u32 lcm = sead::MathCalcCommon<u32>::lcm(static_cast<u32>(mMaxRotationRate),
                                                   static_cast<u32>(fraction.denominator));
    mMaxRotationRate = static_cast<f32>(lcm);
}

void GearMgr::registerActorLink(const ksys::act::BaseProcLink& link,
                                bool use_system_group_handler) {
    {
        const auto lock = sead::makeScopedLock(mCS);
        for (u32 i = 0; i < cEntryCount; ++i) {
            if (mEntries[i].mLink.hasProc() && mEntries[i].mLink == link)
                return;
        }
    }

    {
        const auto lock = sead::makeScopedLock(mCS);
        for (u32 i = 0; i < cEntryCount; ++i) {
            Entry& entry = mEntries[i];
            if (entry.mLink.hasProc())
                continue;

            entry.mLink = link;
            entry.mUseSystemGroupHandler = use_system_group_handler;

            if (use_system_group_handler) {
                auto* actor = sead::DynamicCast<ksys::act::Actor>(link.getProc(nullptr, nullptr));
                if (actor && actor->getPhysics())
                    actor->getPhysics()->setSystemGroupHandler(mSystemGroupHandler);
            }
            return;
        }
    }
}

void GearMgr::registerActor(ksys::act::Actor* actor, bool use_system_group_handler) {
    if (!actor)
        return;

    {
        const auto lock = sead::makeScopedLock(mCS);
        for (u32 i = 0; i < cEntryCount; ++i) {
            if (mEntries[i].mLink.hasProc() && mEntries[i].mLink.hasProcById(actor))
                return;
        }
    }

    {
        const auto lock = sead::makeScopedLock(mCS);
        for (u32 i = 0; i < cEntryCount; ++i) {
            Entry& entry = mEntries[i];
            if (entry.mLink.hasProc())
                continue;

            entry.mLink.acquire(actor, false);
            entry.mUseSystemGroupHandler = use_system_group_handler;

            if (use_system_group_handler && actor->getPhysics())
                actor->getPhysics()->setSystemGroupHandler(mSystemGroupHandler);
            return;
        }
    }
}

void GearMgr::resetEntry(Entry* entry) {
    if (entry->mUseSystemGroupHandler) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(entry->mLink.getProc(nullptr, nullptr));
        if (actor && actor->getPhysics()) {
            auto* physics = actor->getPhysics();
            physics->setSystemGroupHandler(physics->getSystemGroupHandler(0));
            physics->setSystemGroupHandler(physics->getSystemGroupHandler(1));
        }
    }

    entry->mLink.reset();
}

void GearMgr::unregisterActor(ksys::act::Actor* actor) {
    if (!actor)
        return;

    const auto lock = sead::makeScopedLock(mCS);
    for (u32 i = 0; i < cEntryCount; ++i) {
        Entry& entry = mEntries[i];
        if (!(entry.mLink.hasProc() && entry.mLink.hasProcById(actor)))
            continue;

        if (entry.mUseSystemGroupHandler) {
            auto* physics = actor->getPhysics();
            if (physics) {
                physics->setSystemGroupHandler(physics->getSystemGroupHandler(0));
                physics->setSystemGroupHandler(physics->getSystemGroupHandler(1));
            }
        }

        entry.mLink.reset();
        break;
    }
}

void GearMgr::requestRegisterActor(ksys::act::Actor* actor, bool use_system_group_handler) {
    if (!actor)
        return;

    const auto lock = sead::makeScopedLock(mCS);
    mCurrentEntry.mLink.acquire(actor, false);
    mCurrentEntry.mUseSystemGroupHandler = use_system_group_handler;
}

void GearMgr::cancelRegisterRequest(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mCS);
    if (mCurrentEntry.mLink.hasProc() && mCurrentEntry.mLink.hasProcById(actor))
        mCurrentEntry.mLink.reset();
}

// NON_MATCHING: register allocation differs; the scanning logic is identical.
void GearMgr::postCalc_() {
    for (u32 i = 0; i < cEntryCount; ++i) {
        Entry& entry = mEntries[i];
        if (!entry.mLink.hasProc())
            continue;

        auto* actor = sead::DynamicCast<ksys::act::Actor>(entry.mLink.getProc(nullptr, nullptr));
        if (!actor || !actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget))
            continue;

        if (actor->hasPlacementLinkForBasicSig() && !actor->checkBasicSig()) {
            {
                const auto lock = sead::makeScopedLock(mCS);
                mCurrentEntry.mLink = entry.mLink;
                mCurrentEntry.mUseSystemGroupHandler = entry.mUseSystemGroupHandler;
            }

            resetEntry(&entry);

            {
                const auto lock = sead::makeScopedLock(mCS);
                mFlags[mDirection] &= ~4u;
            }
        }
        break;
    }

    if (!mCurrentEntry.mLink.hasProc())
        return;

    auto* actor =
        sead::DynamicCast<ksys::act::Actor>(mCurrentEntry.mLink.getProc(nullptr, nullptr));
    if (!actor || !actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget))
        return;

    if (!actor->hasPlacementLinkForBasicSig() || !actor->checkBasicSig())
        return;

    registerActorLink(mCurrentEntry.mLink, mCurrentEntry.mUseSystemGroupHandler);

    {
        const auto lock = sead::makeScopedLock(mCS);
        // The original compares the link with itself here.
        if (mCurrentEntry.mLink.hasProc() && mCurrentEntry.mLink == mCurrentEntry.mLink)
            mCurrentEntry.mLink.reset();
    }

    {
        const auto lock = sead::makeScopedLock(mCS);
        mFlags[mDirection] |= 4u;
    }
}

void GearMgr::setStopped(bool stopped) {
    const auto lock = sead::makeScopedLock(mCS);
    u32& flags = mFlags[mDirection];
    if (stopped)
        flags |= 4u;
    else
        flags &= ~4u;
}

// NON_MATCHING: the constant is loaded with a different addressing mode; the logic is identical.
void GearMgr::setDirection(bool direction) {
    const auto lock = sead::makeScopedLock(mCS);
    u32& flags = mFlags[mDirection];
    if (direction)
        flags |= 1u;
    else
        flags &= ~1u;

    mTimer.reset(sDirectionChangeTime);
}

// NON_MATCHING: the compiler narrows one load to a byte and sign-extends another index; the
// logic is identical.
bool GearMgr::requestMinRotationRate(f32 rate) {
    if (rate < 0.0f)
        return false;

    const u32 direction_flags = mFlags[mDirection ^ 1];
    if (direction_flags & 4u)
        return false;

    bool applied = false;
    {
        const auto lock = sead::makeScopedLock(mCS);
        f32& rotation_rate = mRotationRates[mRequestedDirection];
        if (rotation_rate > rate) {
            rotation_rate = rate;
            applied = true;
        }
    }

    return applied;
}

void GearMgr::setRotationSpeed(f32 speed) {
    const auto lock = sead::makeScopedLock(mCS);
    mRotationSpeed = speed;
}

bool GearMgr::requestUpdate() {
    mRequestFlags[mRequestedDirection] |= 2u;
    return (mRequestFlags[mRequestedDirection ^ 1] >> 1) & 1;
}

// NON_MATCHING: register allocation and equivalent expression forms differ; the state machine
// logic is identical.
void GearMgr::updateCogWheelState() {
    f32 state = sead::Mathf::clamp(mCogWheelState, 0.0f, 1.0f);
    act::dampValueTowardsTarget(&mDampRate, state);

    XLink::setGlobalPropertyValue(XLink::sInstance, 0x2c, state);
    XLink::setGlobalPropertyValue(XLink::sInstance, 0x2d, mDampedValue);

    const f32 epsilon = 1.1920929e-07f;
    bool cog_wheel_stopped;
    if (mCogWheelState + mRotationRates[mRequestedDirection ^ 1] <= epsilon)
        cog_wheel_stopped = true;
    else
        cog_wheel_stopped = (mFlags[mDirection ^ 1] & 4) != 0;
    ksys::gdt::setFlag_FinalTrial_CogWheelStop(cog_wheel_stopped);

    if ((mFlags[0] ^ mFlags[1]) & 1u)
        mGlobalFlags |= 2u;
    else
        mGlobalFlags &= ~2u;

    const u32 direction_flags = mFlags[mDirection];
    const bool scene_idle = ksys::getSceneStatus() == 0;
    const bool paused = ksys::phys::System::instance()->isPaused();
    const bool fading = ksys::ui::isFadeDemoOrFadeScreenOpened();

    const s32 new_direction = mDirection ^ 1;
    mDirection = new_direction;
    mFlags[new_direction] = direction_flags;

    mPlayedVibration = false;
    const bool was_stopped = mStopped;

    const bool can_update = scene_idle && !(paused || fading);

    if (was_stopped && !(mFlags[new_direction ^ 1] & 4))
        mPlayedVibration = true;

    mStopped = (mFlags[new_direction ^ 1] & 4) != 0;

    if (mFlags[new_direction ^ 1] & 4) {
        mCogWheelState = 0.0f;
        mRotationRates[mRequestedDirection] = mRotationRates[mRequestedDirection ^ 1];
        if (can_update)
            mTimer.update();
    } else {
        if (!(mGlobalFlags & 8u)) {
            if (mGlobalFlags & 0x20u) {
                mGlobalFlags = (mGlobalFlags & ~0x28u) | 8u;
                ksys::gdt::setFlag_Used_App_FinalTrial(true);
            }
        }

        if (can_update)
            updateRotation();
    }
}

// NON_MATCHING: register allocation and index sign-extension differ; the rotation logic is
// identical.
void GearMgr::updateRotation() {
    const s32 direction = mRequestedDirection;
    u32 request_flags = mRequestFlags[direction];
    if (!(request_flags & 2u))
        return;

    const u32 other_flags = mFlags[mDirection ^ 1];
    if (other_flags & 1u)
        request_flags |= 1u;
    else
        request_flags &= ~1u;
    mRequestFlags[direction] = request_flags;

    const bool flag_a = (other_flags & 1u) != 0;
    const bool flag_b = (mRequestFlags[0] & 1u) != 0;
    const bool flag_c = (mRequestFlags[1] & 1u) != 0;

    if ((mRequestFlags[0] ^ mRequestFlags[1]) & 1u)
        mGlobalFlags |= 1u;
    else
        mGlobalFlags &= ~1u;

    const bool toggle_bit4 = ((mGlobalFlags >> 3) & 1u) ^ ((mGlobalFlags >> 4) & 1u);
    if (mGlobalFlags & 8u)
        mGlobalFlags |= 0x10u;
    else
        mGlobalFlags &= ~0x10u;
    if (toggle_bit4)
        mGlobalFlags |= 4u;
    else
        mGlobalFlags &= ~4u;

    const f32 sign = (mRequestFlags[direction] & 1u) ? 1.0f : -1.0f;
    mTimer.update();

    if (flag_b != flag_c) {
        mRotationRates[0] = 5.0f;
        mRotationRates[1] = 5.0f;
        mCogWheelState = 5.0f;
        requestDirectionChangeVibration();
    } else {
        mCogWheelState = mRotationRates[direction];
    }

    bool sandwich_detected;
    if (flag_a)
        sandwich_detected = ksys::gdt::getFlag_FinalTrial_SandwichDetection();
    else
        sandwich_detected = ksys::gdt::getFlag_FinalTrial_SandwichDetection02();

    if (sandwich_detected) {
        mRotationRates[0] = 0.0f;
        mRotationRates[1] = 0.0f;
        mCogWheelState = 0.0f;
    }

    f32 delta;
    if (sUsePhysicsTimeStep)
        delta = ksys::phys::System::instance()->getDeltaTime();
    else
        delta = ksys::VFR::instance()->getDeltaFrame();

    const f32 old_angle = mAngle;
    const f32 rotation = sign * (delta * mRotationSpeed * mCogWheelState);
    mPrevAngle = old_angle;
    mRotationDelta = rotation;
    mAngle = old_angle + rotation;
    // The original always advances the physics angle with the physics time step, even when the
    // branch above selected the frame delta for mAngle.
    mNextAngle = old_angle + sign * (mRotationSpeed * mCogWheelState) *
                                 ksys::phys::System::instance()->getDeltaTime();

    const f32 full_rotation = mMaxRotationRate * (sead::Mathf::pi() * 2.0f);
    if (sead::Mathf::abs(mAngle) >= full_rotation)
        mAngle = 0.0f;

    mRequestedDirection ^= 1;
    mRequestFlags[mRequestedDirection] = request_flags & ~2u;
    mRotationRates[mRequestedDirection] = 1.0f;
}

}  // namespace uking
