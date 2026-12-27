#include "Game/Actor/actGuardianBrokenLegPart.h"

#include "KingSystem/Physics/Constraint/physConstraint.h"

namespace uking::act {

void GuardianBrokenLegPart::finalize(const GuardianComponent::PreDeleteArg& arg) {
    if (mParentConstraint) {
        ksys::phys::Constraint::destroy(mParentConstraint);
        mParentConstraint = nullptr;
    }
    if (mKneeConstraint) {
        ksys::phys::Constraint::destroy(mKneeConstraint);
        mKneeConstraint = nullptr;
    }
}

}  // namespace uking::act
