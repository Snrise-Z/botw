#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"

namespace ksys::act {

// Bitmask of awareness senses to skip; bit 1 (hearing) is skipped by default.
u8 sSenseFlags = 2;

// NON_MATCHING: the original schedules the member initialisation stores in a different order
// and zeroes mSightPosition with immediate stores rather than copying sead::Vector3f::zero; the
// same values are written and the same constructors are called.
AwarenessInstance::AwarenessInstance() = default;

AwarenessInstance::~AwarenessInstance() {
    finalize();
}

void AwarenessInstance::calcForEvent() {
    _300 = 0;
    _304 = -1;

    mSourcePool.clear();

    if (!(sSenseFlags & 1) && mSightSensor)
        mSightSensor->clearSources();
    if (!(sSenseFlags & 2) && mHearingSensor)
        mHearingSensor->clearSources();
    if (!(sSenseFlags & 4) && mSenseSensor)
        mSenseSensor->clearSources();
    if (!(sSenseFlags & 8) && mWorrySensor)
        mWorrySensor->clearSources();
}

void AwarenessInstance::sleep() {
    disable();
}

void AwarenessInstance::disable() {
    if (Awareness::instance()) {
        Awareness::instance()->mInstances.deregisterInstance(this);
        mEnabled = false;
    }

    if (mSightSensor) {
        mSightSensor->clearSources();
        mSightSensor->setEnabled(false);
    }
    if (mHearingSensor) {
        mHearingSensor->clearSources();
        mHearingSensor->setEnabled(false);
    }
    if (mSenseSensor) {
        mSenseSensor->clearSources();
        mSenseSensor->setEnabled(false);
    }
    if (mWorrySensor) {
        mWorrySensor->clearSources();
        mWorrySensor->setEnabled(false);
    }
}

bool AwarenessInstance::enable() {
    if (!mSightSensor || !mSightSensor->isEnabled()) {
        if ((!mHearingSensor || !mHearingSensor->isEnabled()) &&
            (!mSenseSensor || !mSenseSensor->isEnabled()) &&
            (!mWorrySensor || !mWorrySensor->isEnabled()) && !mEnabled) {
            if (!Awareness::instance() || !Awareness::instance()->mInstances.registerInstance(this))
                return false;
            mEnabled = true;
        }
    }

    if (mSightSensor)
        mSightSensor->setEnabled(true);
    if (mHearingSensor)
        mHearingSensor->setEnabled(true);
    if (mSenseSensor)
        mSenseSensor->setEnabled(true);
    if (mWorrySensor)
        mWorrySensor->setEnabled(true);
    return true;
}

// NON_MATCHING: this build materialises "return true" inline at every sensor check while the
// original branches to a single shared epilogue; the checks and the returned value are identical.
bool AwarenessInstance::hasAnySensorEnabled() const {
    return (mSightSensor && mSightSensor->isEnabled()) ||
           (mHearingSensor && mHearingSensor->isEnabled()) ||
           (mSenseSensor && mSenseSensor->isEnabled()) ||
           (mWorrySensor && mWorrySensor->isEnabled()) || mEnabled;
}

}  // namespace ksys::act
