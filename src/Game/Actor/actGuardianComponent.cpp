#include "Game/Actor/actGuardianComponent.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actGuardian.h"
#include "Game/Actor/actGuardianLeggedMoveController.h"
#include "Game/Actor/actGuardianPart.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

void GuardianComponent::preDelete2_(const PreDeleteArg& arg) {
    ai::removeDamageCallbackTiming(this, &mDamageCallback);
    if (mPart) {
        mPart->finalize(arg);
        delete mPart;
        mPart = nullptr;
    }
    DynamicActor::preDelete2_(arg);
}

GuardianLeggedMoveController* GuardianComponent::getParentMoveController() const {
    const auto* parent = sead::DynamicCast<Guardian>(mParentLink.getProc(nullptr, nullptr));
    auto* controller = parent ? parent->mMoveController : nullptr;
    return sead::DynamicCast<GuardianLeggedMoveController>(controller);
}

bool GuardianComponent::canWakeUp_() {
    if (!DynamicActor::canWakeUp_())
        return false;

    ksys::act::ActorLinkConstDataAccess parent;
    ksys::act::acquireActor(&mParentLink, &parent);
    return parent.isStateCalc();
}

}  // namespace uking::act
