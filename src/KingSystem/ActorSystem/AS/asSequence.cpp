#include "KingSystem/ActorSystem/AS/asSequence.h"

namespace ksys::as {

const sead::SafeString& Sequence::getASName() const {
    if (!mAnimObj)
        return sead::SafeString::cEmptyString;

    return mSkeletalAnm->mName;
}

}  // namespace ksys::as
