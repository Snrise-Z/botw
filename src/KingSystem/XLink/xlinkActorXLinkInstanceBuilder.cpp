#include "KingSystem/XLink/xlinkActorXLinkInstanceBuilder.h"

#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkUtil.h"

namespace ksys::xlink {

ActorXLinkInstanceBuilder::ActorXLinkInstanceBuilder()
    : mActor(nullptr), mActorName(), mXLinkSettingName(), mMtx(nullptr), mRootPos(nullptr),
      mScale(nullptr), mModel(nullptr), mType(0) {}

ActorEffects* ActorXLinkInstanceBuilder::build(sead::Heap* heap) const {
    sead::FixedSafeString<64> elink_user;
    sead::SafeString slink_user;
    if (!getElinkAndSlinkUsersByActorName(&elink_user, &slink_user, mActorName, mXLinkSettingName))
        return nullptr;

    auto* effects = new (heap) ActorEffects(*this);
    effects->init(*this, elink_user, slink_user, heap);
    return effects;
}

}  // namespace ksys::xlink
