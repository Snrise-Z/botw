#include "Game/Actor/actGolemIk.h"
#include "Game/Actor/actLegIkPair.h"
#include "Game/Actor/actLegIkPairWithExtraIk.h"

namespace uking::act {

void GolemIk::setLegIkEnabledByBone(const sead::SafeString& name, bool enabled) {
    if (mArmIk) {
        if (mArmIk->getFirstFootBoneName() == name) {
            mArmIk->setFirstFootEnabled(enabled);
            return;
        }
        if (mArmIk->getSecondFootBoneName() == name) {
            mArmIk->setSecondFootEnabled(enabled);
            return;
        }
    }
    if (mLegsIk) {
        if (mLegsIk->getFirstFootBoneName() == name)
            mLegsIk->setFirstFootEnabled(enabled);
        else if (mLegsIk->getSecondFootBoneName() == name)
            mLegsIk->setSecondFootEnabled(enabled);
    }
}

void GolemIk::setLegIkDeepRaycastByBone(const sead::SafeString& name, bool enabled) {
    if (mArmIk) {
        if (mArmIk->getFirstFootBoneName() == name) {
            mArmIk->setFirstFootDeepRaycast(enabled);
            return;
        }
        if (mArmIk->getSecondFootBoneName() == name) {
            mArmIk->setSecondFootDeepRaycast(enabled);
            return;
        }
    }
    if (mLegsIk) {
        if (mLegsIk->getFirstFootBoneName() == name)
            mLegsIk->setFirstFootDeepRaycast(enabled);
        else if (mLegsIk->getSecondFootBoneName() == name)
            mLegsIk->setSecondFootDeepRaycast(enabled);
    }
}

}  // namespace uking::act
