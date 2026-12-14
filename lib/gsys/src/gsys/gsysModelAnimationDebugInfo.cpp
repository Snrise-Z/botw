#include "gsys/gsysModelAnimationDebugInfo.h"

#include <basis/seadNew.h>

namespace gsys {

ModelAnimationDebugInfo::~ModelAnimationDebugInfo() {
    delete[] mObj0.mBuffer;
    delete[] mObj1.mBuffer;
}

// NON_MATCHING: register allocation only; the two halves of the initialization check are tested
// in the opposite order and clang assigns the -1 constant and the object base address to
// different registers. The logic and the memory accesses are identical.
void ModelAnimationDebugInfo::initialize(const nn::g3d::SkeletalAnimObj::InitializeArgument& arg,
                                         sead::Heap* heap) {
    const nn::g3d::ResSkeletalAnim* res_anim = arg.mResAnim;
    const u64 memory_size = arg.mMemorySize;

    mState0.mPrevAnim = -1;
    mState0.mCurrentAnim = -1;
    mObj0.mAnimIndex = 0;
    mState0.mFlags = 0;

    if (memory_size != 0 && res_anim != nullptr) {
        void* buffer = new (heap, 0x10) u8[memory_size];
        mObj0.Initialize(arg, buffer, memory_size);
        mObj0.mFrameCtrl->mCallback = nn::g3d::AnimFrameCtrl::PlayLoop;

        mState1.mPrevAnim = -1;
        mState1.mCurrentAnim = -1;
        mObj1.mAnimIndex = 0;
        mState1.mFlags = 0;

        buffer = new (heap, 0x10) u8[memory_size];
        mObj1.Initialize(arg, buffer, memory_size);
    } else {
        mObj0.mFrameCtrl->mCallback = nn::g3d::AnimFrameCtrl::PlayLoop;

        mState1.mPrevAnim = -1;
        mState1.mCurrentAnim = -1;
        mObj1.mAnimIndex = 0;
        mState1.mFlags = 0;
    }
    mObj1.mFrameCtrl->mCallback = nn::g3d::AnimFrameCtrl::PlayLoop;
}

}  // namespace gsys
