#include "gsys/gsysGPUStressAnalyzer.h"

#include <container/seadPtrArray.h>
#include <heap/seadHeap.h>
#include "gsys/gsysModelScene.h"

namespace gsys {

GPUStressAnalyzer::GPUStressAnalyzer()
    : mContexts(), mCurrentIndex(0), mStatusFlags(0), mOptionFlags(0), mTargetValue(92.0f),
      mThreshold(2.0f), mRate(2.0f), _30(2.0f), _34(0.03f), _38(0.05f) {}

GPUStressAnalyzer::~GPUStressAnalyzer() {}

// NON_MATCHING: the compiler emits the inlined per-context construction (which clears only the
// history flags) separately from the shared initialisation loop (which clears the flags and values
// for every context), uses a different unroll width for the clearing and allocates registers
// differently; the set of cleared fields and the initialisation itself are identical.
void GPUStressAnalyzer::initialize(sead::Heap* heap) {
    mStatusFlags = 0x804;
    mOptionFlags |= 7;

    mContexts.tryAllocBuffer(2, heap);
    for (s32 i = 0; i < mContexts.size(); i++) {
        Context& c = mContexts[i];
        c.mValue = 0.0f;
        c.mValueDelta = 0.0f;
        c.mStressValue = 0.0f;
        c.mPrevState = State::Idle;
        c.mState = State::Idle;
        c.mMoveDir = MoveDir::None;
        c.mFlags = 0;
        c.mAdjustors.tryAllocBuffer(3, heap);
        c.mAdjustors[0] = &c.mFrameScale;
        c.mAdjustors[1] = &c.mFXAA;
        c.mAdjustors[2] = &c.mLPP;
        c.mHistoryIndex = 0;
        for (s32 j = 0; j < 256; j++) {
            c.mHistory[j].flags = 0;
            c.mHistory[j].value = 0;
        }
    }

    mTargetValue = 92.0f;
}

void GPUStressAnalyzer::AdjustorFXAA::calc() {
    if (mValue > 0.0f) {
        mValue += mStep;
        if (mValue > 1.0f)
            mValue = 1.0f;
    }

    if (mMax > mMin) {
        mMax += -0.01f;
        if (mMax < mMin)
            mMax = mMin;
    }
}

void GPUStressAnalyzer::AdjustorLPP::calc() {
    if (mMax > mMin) {
        mMax += -0.01f;
        if (mMax < mMin)
            mMax = mMin;
    }
}

// NON_MATCHING: the compiler recomputes the address of each context member before every use instead
// of hoisting the member pointers into registers, and lays out the state switch and its two inner
// switches slightly differently; the logic and arithmetic are otherwise the same.
void GPUStressAnalyzer::calc(sead::PtrArray<ModelScene>* scenes) {
    agl::fctr::GPUStressChecker* checker = agl::fctr::GPUStressChecker::instance();

    const s32 count = mContexts.size();
    mCurrentIndex = checker->mCurrentView;
    if (count == 0)
        return;

    if (checker->mViewLimit != 0) {
        for (s32 i = 0; i < count; i++) {
            if (static_cast<u32>(i) >= checker->mViewLimit)
                break;

            Context& c = mContexts[i];

            for (s32 j = 0; j < c.mAdjustors.size(); j++) {
                Adjustor* adjustor = c.mAdjustors[j];
                for (s32 k = 0; k < scenes->size(); k++)
                    adjustor->preCalcImpl_(k, (*scenes)[k], (mStatusFlags & 1) != 0);
            }

            if ((mStatusFlags & 1) == 0) {
                for (s32 j = 0; j < c.mAdjustors.size(); j++) {
                    Adjustor* adjustor = c.mAdjustors[j];
                    for (s32 k = 0; k < scenes->size(); k++)
                        adjustor->restoreImpl_(k, (*scenes)[k]);
                }
                return;
            }

            const u32 oldFlags = c.mFlags;
            const u32 shiftedFlags = oldFlags << 1;
            c.mFlags = shiftedFlags | (mCurrentIndex == i ? 1 : 0);
            const bool active = (shiftedFlags & 4) != 0;

            f32 value;
            if (active) {
                const s32 viewIndex = i < 2 ? i : 0;
                agl::fctr::GPUStressChecker::View& view = checker->mViews[viewIndex];
                value = view.mValue;
                c.mValue = value;
                if (view.mValid != 0) {
                    s32 index = view.mIndex;
                    if (index >= view.mCapacity)
                        index -= view.mCapacity;
                    c.mStressValue = *reinterpret_cast<f32*>(reinterpret_cast<u8*>(view.mRecords) +
                                                             index * 0x18 + 0x14);
                } else {
                    c.mStressValue = value;
                }
            } else {
                value = c.mValue;
            }

            f32 deviation = value - mTargetValue;
            if (deviation < 0.0f)
                deviation = -deviation;

            f32 reference = value;
            if ((mStatusFlags & (1 << 10)) != 0) {
                reference = c.mStressValue;
                deviation = reference - mTargetValue;
                if (deviation < 0.0f)
                    deviation = -deviation;
            }

            const f32 diff = mTargetValue - reference;
            const f32 scaled = diff * 0.01f;
            f32* rate = scaled < 0.0f ? &c.mFrameScale.mUpRate : &c.mFrameScale.mDownRate;
            f32* gain = scaled < 0.0f ? &c.mFrameScale.mUpGain : &c.mFrameScale.mDownGain;

            bool resetCheck = false;
            State state = c.mState;

            for (;;) {
                switch (state) {
                case State::Idle:
                    if (!active) {
                        state = State::Idle;
                        break;
                    }
                    if (diff > 0.0f) {
                        state = State::Start;
                        c.mState = State::Start;
                        break;
                    }
                    if ((mOptionFlags & 2) != 0 && c.mFXAA.mValue > 0.0f) {
                        c.mFXAA.mValue = 0.0f;
                        resetCheck = true;
                        state = State::Idle;
                        break;
                    }
                    if ((mOptionFlags & 4) != 0 && !c.mLPP.mEnabled) {
                        resetCheck = true;
                        c.mLPP.mEnabled = true;
                        break;
                    }
                    state = State::Finish;
                    c.mState = State::Finish;
                    break;

                case State::Start:
                    if (!active) {
                        state = State::Start;
                        break;
                    }
                    if (diff < 0.0f) {
                        state = State::Idle;
                        c.mState = State::Idle;
                        break;
                    }
                    if ((mOptionFlags & 4) != 0 && c.mLPP.mEnabled && c.mLPP.mMax < diff) {
                        state = State::Up;
                        c.mState = State::Up;
                        break;
                    }
                    if ((mOptionFlags & 2) != 0 && c.mFXAA.mValue == 0.0f && c.mFXAA.mMax < diff) {
                        state = State::Down;
                        c.mState = State::Down;
                        break;
                    }
                    state = State::Start;
                    break;

                case State::Up: {
                    switch (c.mMoveDir) {
                    case MoveDir::None:
                        if (mCurrentIndex != i) {
                            state = State::Up;
                            resetCheck = true;
                            break;
                        }
                        c.mLPP.mEnabled = false;
                        state = State::Up;
                        c.mValueDelta = value;
                        c.mMoveDir = MoveDir::Begin;
                        resetCheck = true;
                        break;

                    case MoveDir::Begin:
                        c.mLPP.mEnabled = true;
                        c.mMoveDir = MoveDir::Up;
                        state = State::Up;
                        resetCheck = true;
                        break;

                    case MoveDir::Up: {
                        const f32 v = value - c.mValueDelta + mRate;
                        if (c.mLPP.mMin < v)
                            c.mLPP.mMax = v;
                        c.mMoveDir = MoveDir::Down;
                        state = State::Up;
                        resetCheck = true;
                        break;
                    }

                    case MoveDir::Down:
                        if (!active) {
                            resetCheck = true;
                            state = State::Up;
                            break;
                        }
                        if (c.mLPP.mEnabled && c.mLPP.mMax < diff) {
                            c.mLPP.mEnabled = false;
                            state = State::Up;
                        } else {
                            state = State::Start;
                            c.mState = State::Start;
                        }
                        c.mMoveDir = MoveDir::End;
                        resetCheck = true;
                        break;

                    case MoveDir::End:
                        if (active) {
                            c.mState = State::Start;
                            state = State::Start;
                        } else {
                            state = State::Up;
                        }
                        resetCheck = true;
                        break;

                    default:
                        state = State::Start;
                        c.mState = State::Start;
                        resetCheck = true;
                        break;
                    }
                    break;
                }

                case State::Down: {
                    switch (c.mMoveDir) {
                    case MoveDir::None:
                        if (mCurrentIndex != i) {
                            state = State::Down;
                            resetCheck = true;
                            break;
                        }
                        c.mFXAA.mValue = 0.001f;
                        state = State::Down;
                        c.mValueDelta = value;
                        c.mMoveDir = MoveDir::Begin;
                        resetCheck = true;
                        break;

                    case MoveDir::Begin:
                        c.mFXAA.mValue = 0.0f;
                        c.mMoveDir = MoveDir::Up;
                        state = State::Down;
                        resetCheck = true;
                        break;

                    case MoveDir::Up: {
                        const f32 v = value - c.mValueDelta + mRate;
                        if (c.mFXAA.mMin < v)
                            c.mFXAA.mMax = v;
                        c.mMoveDir = MoveDir::Down;
                        state = State::Down;
                        resetCheck = true;
                        break;
                    }

                    case MoveDir::Down:
                        if (!active) {
                            resetCheck = true;
                            state = State::Down;
                            break;
                        }
                        if (c.mFXAA.mValue != 0.0f || c.mFXAA.mMax >= diff) {
                            state = State::Start;
                            c.mState = State::Start;
                            resetCheck = true;
                            break;
                        }
                        c.mFXAA.mValue = 0.001f;
                        resetCheck = true;
                        state = State::Down;
                        break;

                    case MoveDir::End:
                        if (active) {
                            c.mState = State::Start;
                            state = State::Start;
                        } else {
                            state = State::Down;
                        }
                        resetCheck = true;
                        break;

                    default:
                        state = State::Start;
                        c.mState = State::Start;
                        resetCheck = true;
                        break;
                    }
                    break;
                }

                case State::Finish: {
                    if (!active) {
                        state = State::Finish;
                        break;
                    }
                    if ((mStatusFlags & (1 << 11)) != 0 && deviation < mThreshold) {
                        state = State::Finish;
                        break;
                    }
                    c.mFrameScale.mValue += scaled * (*gain) * (*rate);

                    f32 limit = c.mFrameScale.mLimit;
                    if (limit >= 1.0f) {
                        c.mFrameScale.mLimit = 0.999f;
                        limit = 0.999f;
                    }
                    if (c.mFrameScale.mValue < limit)
                        c.mFrameScale.mValue = limit;

                    if (c.mFrameScale.mValue > 1.0f) {
                        c.mFrameScale.mValue = 1.0f;
                        state = State::Start;
                        c.mState = State::Start;
                    } else if (c.mFrameScale.mValue == 1.0f) {
                        state = State::Start;
                        c.mState = State::Start;
                    } else {
                        state = State::Finish;
                    }
                    break;
                }

                default:
                    break;
                }

                const State prevState = c.mPrevState;
                c.mPrevState = state;
                if (prevState == state)
                    break;

                c.mMoveDir = MoveDir::None;
            }

            if (resetCheck) {
                const s32 viewIndex = i < 2 ? i : 0;
                checker->mViews[viewIndex].mIndex = 0;
                checker->mViews[viewIndex].mValid = 0;
            }

            for (s32 j = 0; j < c.mAdjustors.size(); j++) {
                Adjustor* adjustor = c.mAdjustors[j];
                adjustor->calc();

                if ((mOptionFlags & (1u << j)) != 0) {
                    for (s32 k = 0; k < scenes->size(); k++)
                        adjustor->postCalcImpl_(k, (*scenes)[k]);
                } else {
                    for (s32 k = 0; k < scenes->size(); k++)
                        adjustor->restoreImpl_(k, (*scenes)[k]);
                }
            }

            s32 historyIndex = c.mHistoryIndex;
            if (historyIndex >= 0x100)
                historyIndex = 0;
            HistoryEntry& entry = c.mHistory[historyIndex];
            entry.value = static_cast<s8>(static_cast<s32>(c.mValue));
            entry.lpp = static_cast<s8>(static_cast<s32>(c.mLPP.mMax));
            entry.fxaa = static_cast<s8>(static_cast<s32>(c.mFXAA.mMax));
            entry.frameScale = static_cast<s8>(static_cast<s32>(c.mFrameScale.mValue * 100.0f));

            entry.flags = static_cast<u8>((entry.flags & ~0x01) | (mCurrentIndex == i ? 0x01 : 0));
            entry.flags = static_cast<u8>((entry.flags & ~0x02) | (active ? 0x02 : 0));
            entry.flags =
                static_cast<u8>((entry.flags & ~0x04) | (c.mFXAA.mValue == 0.0f ? 0x04 : 0));
            entry.flags = static_cast<u8>((entry.flags & ~0x08) | (c.mLPP.mEnabled ? 0x08 : 0));
            entry.flags =
                static_cast<u8>((entry.flags & ~0x10) | (c.mFrameScale.mValue != 1.0f ? 0x10 : 0));
        }
    }

    for (s32 i = 0; i < mContexts.size(); i++) {
        Context& c = mContexts[i];
        s32 historyIndex = c.mHistoryIndex + 1;
        if (historyIndex >= 0x100)
            historyIndex = 0;
        c.mHistoryIndex = historyIndex;
    }
}

}  // namespace gsys

namespace agl {
namespace fctr {

GPUStressChecker* GPUStressChecker::sInstance = nullptr;

GPUStressChecker::~GPUStressChecker() {}

}  // namespace fctr
}  // namespace agl
