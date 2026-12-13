#include "KingSystem/XLink/xlinkActorXLinkUser.h"

namespace ksys::xlink {

ActorXLinkUser::ActorXLinkUser(ActorEffects* effects)
    : mEffects(effects), mReservedAssetNames(nullptr), mNumReservedAssetNames(0) {}

ActorXLinkUser::~ActorXLinkUser() = default;

}  // namespace ksys::xlink
