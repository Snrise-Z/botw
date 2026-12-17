#include "KingSystem/XLink/xlinkActorEffects.h"

#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>

namespace ksys::xlink {

void ActorEffects::setSLinkAssetInfoReader(aal::IAssetInfoReadable* reader) {
    if (mSLinkUserInstance != nullptr)
        mSLinkUserInstance->setAssetInfoReader(reader);
}

void ActorEffects::resetELinkEvents() {
    if (mELinkUserInstance != nullptr)
        mELinkUserInstance->killAll();
}

}  // namespace ksys::xlink
