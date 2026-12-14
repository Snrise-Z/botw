#include "KingSystem/ActorSystem/Reaction/actContactReactionUnit.h"
#include <xlink2/xlink2Locator.h>
#include <xlink2/xlink2UserInstance.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace ksys::reaction {

// NON_MATCHING: the field offsets and the executed operations are identical, but the compiler
// allocated a smaller stack frame for the temporary SafeString objects used by findIndex.
ContactReactionUnit::ContactReactionUnit(const CreateArg& arg) : ContactReactionUnitBaseMaybe(arg) {
    if (mActor->getXLink() && mActor->getXLink()->mELinkUserInstance) {
        xlink2::Locator locator;
        mActor->getXLink()->mELinkUserInstance->searchAsset(&locator, "ReactionEffect");
        if (locator.getAssetCallTable())
            mFlags.setBit(11);
    }

    mFlags.setBit(1);

    if (mActor->getName().findIndex("Tree") != -1) {
        if (mActor->getName().findIndex("Trunk") != -1)
            mFlags.setBit(2);
    }
    if (mActor->getName().findIndex("_Trunk") != -1)
        mFlags.setBit(9);

    mReactionFlags |= 3;
}

ContactReactionUnit::~ContactReactionUnit() = default;

}  // namespace ksys::reaction
