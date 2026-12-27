#include "Game/Actor/actGiantEnemyIk.h"
#include "Game/Actor/actGiantArmIk.h"
#include "Game/Actor/actGiantEnemyLegsIk.h"

namespace uking::act {

GiantEnemyIk::~GiantEnemyIk() {
    delete mArmIk;
    delete mLegsIk;
}

void GiantEnemyIk::setLegIkEnabled(bool enabled) {
    if (mLegsIk) {
        mLegsIk->setFirstFootEnabled(enabled);
        mLegsIk->setSecondFootEnabled(enabled);
    }
}

void GiantEnemyIk::setLegIkEnabledByBone(const sead::SafeString& name, bool enabled) {
    LegIkPairBase* legs = mLegsIk;
    if (!legs)
        return;

    const auto& first = legs->getFirstFootIk() ? legs->getFirstFootIk()->getBoneName() :
                                                 sead::SafeString::cEmptyString;
    if (first == name) {
        mLegsIk->setFirstFootEnabled(enabled);
        return;
    }

    legs = mLegsIk;
    const auto& second = legs->getSecondFootIk() ? legs->getSecondFootIk()->getBoneName() :
                                                   sead::SafeString::cEmptyString;
    if (second == name)
        mLegsIk->setSecondFootEnabled(enabled);
}

void GiantEnemyIk::setLegIkDeepRaycastByBone(const sead::SafeString& name, bool enabled) {
    LegIkPairBase* legs = mLegsIk;
    if (!legs)
        return;

    const auto& first = legs->getFirstFootIk() ? legs->getFirstFootIk()->getBoneName() :
                                                 sead::SafeString::cEmptyString;
    if (first == name) {
        mLegsIk->setFirstFootDeepRaycast(enabled);
        return;
    }

    legs = mLegsIk;
    const auto& second = legs->getSecondFootIk() ? legs->getSecondFootIk()->getBoneName() :
                                                   sead::SafeString::cEmptyString;
    if (second == name)
        mLegsIk->setSecondFootDeepRaycast(enabled);
}

void GiantEnemyIk::clearLegIkDeepRaycast() {
    if (mLegsIk) {
        mLegsIk->setFirstFootDeepRaycast(false);
        mLegsIk->setSecondFootDeepRaycast(false);
    }
}

}  // namespace uking::act
