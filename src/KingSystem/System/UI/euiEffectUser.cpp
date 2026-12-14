#include "KingSystem/System/UI/euiEffectUser.h"

#include <nn/ui2d/ui2d_Pane.h>

#include <xlink2/xlink2UserInstance.h>

namespace eui {

// NON_MATCHING: the compiler does not vectorise the pane-matrix transpose loop, so the copy is
// emitted element by element instead of with wide loads and stores.
void EffectUser::calc() const {
    const s32 count = mBones.mCount;
    Bone* bones = mBones.mData;
    for (s32 i = 0; i < count; ++i) {
        Bone& bone = bones[i];
        const nn::util::MatrixT4x3fType& src = bone.mPane->GetMtx();
        sead::Matrix44f& dst = bone.mWorldMtx;
        for (s32 row = 0; row < 4; ++row) {
            dst.m[row][0] = src.m[0][row];
            dst.m[row][1] = src.m[1][row];
            dst.m[row][2] = src.m[2][row];
            dst.m[row][3] = 0.0f;
        }
    }

    mUserInstance->preCalc();
    mUserInstance->postCalc();
}

void EffectUser::destroy() const {
    mUserInstance->destroy();
}

void EffectUser::activate() const {
    mUserInstance->setIsActive(true);

    const s32 count = mNumActiveActionSlots;
    ActionSlot* slots = mActionSlots.mData;
    for (s32 i = 0; i < count; ++i)
        slots[i].mIsActive = false;
}

void EffectUser::setIsActive([[maybe_unused]] bool is_active) const {
    mUserInstance->setIsActive(false);
}

}  // namespace eui
