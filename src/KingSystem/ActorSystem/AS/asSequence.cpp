#include "KingSystem/ActorSystem/AS/asSequence.h"

namespace ksys::as {

// NON_MATCHING: value-initializing the slot ranges folds the second null store to each of the
// three parameter pointers into the range initialization. The same bytes are initialized.
Sequence::Sequence() : mBoneWeightRanges() {}

const sead::SafeString& Sequence::getASName() const {
    if (!mAnimObj)
        return sead::SafeString::cEmptyString;

    return mSkeletalAnm->mName;
}

void Sequence::setBoneWeightRange(s32 first_slot, s32 split_slot, s32 end_slot, s32 range_index,
                                  res::ASSetting::BoneParams* params) {
    if (split_slot >= end_slot || first_slot >= split_slot || !params)
        return;

    auto& range = mBoneWeightRanges[range_index];
    range.mFirstSlot = s16(first_slot);
    range.mSplitSlot = s16(split_slot);
    range.mEndSlot = s16(end_slot);
    range.mBoneParams = params;
}

}  // namespace ksys::as
