#include "KingSystem/XLink/xlinkActorXLinkUser.h"

namespace ksys::xlink {

ActorXLinkUser::ActorXLinkUser(ActorEffects* effects)
    : mEffects(effects), mReservedAssetNames(nullptr), mNumReservedAssetNames(0) {}

ActorXLinkUser::~ActorXLinkUser() = default;

void ActorXLinkUser::setReservedAssetNames(const char** names, s32 num) {
    mReservedAssetNames = names;
    mNumReservedAssetNames = num;
}

}  // namespace ksys::xlink
