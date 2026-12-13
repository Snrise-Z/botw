#include "KingSystem/XLink/xlinkActorXLinkInstanceBuilder.h"

namespace ksys::xlink {

ActorXLinkInstanceBuilder::ActorXLinkInstanceBuilder()
    : mActor(nullptr), mActorName(), mXLinkSettingName(), mMtx(nullptr), mRootPos(nullptr),
      mScale(nullptr), mModel(nullptr), mType(0) {}

}  // namespace ksys::xlink
