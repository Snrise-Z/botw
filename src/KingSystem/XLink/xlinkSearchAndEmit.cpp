#include "KingSystem/XLink/xlinkSearchAndEmit.h"

#include <xlink2/xlink2UserInstanceELink.h>
#include <xlink2/xlink2UserInstanceSLink.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace ksys::xlink {

// NON_MATCHING: the two discarded Handle results are allocated in the same stack slot, so the
// stack frame is 0x10 smaller than in the original (the logic is identical).
void xlinkSearchAndEmit(act::Actor* actor, const char* asset_key_name, SearchType type,
                        ::eft::Effect* effect) {
    if (!actor)
        return;

    auto* effects = actor->getXLink();
    if (!effects)
        return;

    if ((type == SearchType::ELink || type == SearchType::Both) && effects->mELinkUserInstance) {
        auto* elink = static_cast<xlink2::UserInstanceELink*>(effects->mELinkUserInstance);
        if (effect)
            elink->searchAndEmit(asset_key_name, &effect->mELink);
        else
            elink->searchAndEmit(asset_key_name);
    }

    if ((type == SearchType::SLink || type == SearchType::Both) && effects->mSLinkUserInstance) {
        auto* slink = static_cast<xlink2::UserInstanceSLink*>(effects->mSLinkUserInstance);
        if (effect)
            slink->searchAndEmit(asset_key_name, &effect->mSLink);
        else
            slink->searchAndEmit(asset_key_name);
    }
}

// NON_MATCHING: The two discarded searchAndEmit results share a stack slot here. The original
// reserves separate slots for the ELink and SLink handles, making its frame 16 bytes larger.
void xlinkSearchAndEmit(ActorEffects* effects, const char* asset_key_name, SearchType type,
                        ::eft::Effect* effect) {
    if ((type == SearchType::ELink || type == SearchType::Both) && effects->mELinkUserInstance) {
        auto* elink = effects->mELinkUserInstance;
        if (effect)
            elink->searchAndEmit(asset_key_name, &effect->mELink);
        else
            elink->searchAndEmit(asset_key_name);
    }

    if ((type == SearchType::SLink || type == SearchType::Both) && effects->mSLinkUserInstance) {
        auto* slink = effects->mSLinkUserInstance;
        if (effect)
            slink->searchAndEmit(asset_key_name, &effect->mSLink);
        else
            slink->searchAndEmit(asset_key_name);
    }
}

// NON_MATCHING: Clang reuses a single stack slot for the two discarded searchAndHold results,
// reducing the frame by 16 bytes. The original gives each handle a separate slot.
void flyingObjectEmitXlink(act::Actor* actor, const char* asset_key_name, SearchType type,
                           ::eft::Effect* effect) {
    auto* effects = actor->getXLink();
    if (!effects)
        return;

    if ((type == SearchType::ELink || type == SearchType::Both) && effects->mELinkUserInstance) {
        auto* elink = effects->mELinkUserInstance;
        if (effect)
            elink->searchAndHold(asset_key_name, &effect->mELink);
        else
            elink->searchAndHold(asset_key_name);
    }

    if ((type == SearchType::SLink || type == SearchType::Both) && effects->mSLinkUserInstance) {
        auto* slink = effects->mSLinkUserInstance;
        if (effect)
            slink->searchAndHold(asset_key_name, &effect->mSLink);
        else
            slink->searchAndHold(asset_key_name);
    }
}

}  // namespace ksys::xlink
