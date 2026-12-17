#include "KingSystem/ActorSystem/AS/asSequence.h"

namespace ksys::as {

const sead::SafeString& Sequence::getASName() const {
    if (!mAnimObj)
        return sead::SafeString::cEmptyString;

    // The AS name follows the animation header.
    const auto* animation = static_cast<const u8*>(mSkeletalAnm);
    return *reinterpret_cast<const sead::SafeString*>(animation + 8);
}

}  // namespace ksys::as
