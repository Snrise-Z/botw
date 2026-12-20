#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <fctr/aglGPUStressChecker.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
template <typename T>
class PtrArray;
}  // namespace sead

namespace gsys {

class ModelScene;

/// Adjusts a single GPU-related render setting in order to stress the GPU.
///
/// The analyzer owns one set of adjustors per view. Each adjustor may hook into the per-scene
/// pre/post-calculation steps; only the FXAA and LPP adjustors adjust their own value in calc(),
/// while the frame scale adjustor's value is driven directly by the analyzer.
class GPUStressAnalyzer : public sead::hostio::Node {
public:
    class Adjustor {
    public:
        virtual void init(sead::Heap* heap) = 0;
        virtual void calc() = 0;
        virtual void preCalcImpl_(s32 index, ModelScene* scene, bool flag) = 0;
        virtual void postCalcImpl_(s32 index, ModelScene* scene) = 0;
        virtual void restoreImpl_(s32 index, ModelScene* scene) = 0;
    };

    class AdjustorFrameScale : public Adjustor {
    public:
        AdjustorFrameScale()
            : mValue(1.0f), mLimit(0.8f), mUpRate(0.2f), mUpGain(1.0f), mDownRate(0.2f),
              mDownGain(1.0f) {}

        void init(sead::Heap* heap) override {}
        void calc() override {}
        void preCalcImpl_(s32 index, ModelScene* scene, bool flag) override {}
        void postCalcImpl_(s32 index, ModelScene* scene) override {}
        void restoreImpl_(s32 index, ModelScene* scene) override {}

        f32 mValue;     // 0x08
        f32 mLimit;     // 0x0c
        f32 mUpRate;    // 0x10
        f32 mUpGain;    // 0x14
        f32 mDownRate;  // 0x18
        f32 mDownGain;  // 0x1c
    };

    class AdjustorFXAA : public Adjustor {
    public:
        AdjustorFXAA() : mValue(1.0f), mMin(5.0f), mMax(5.0f), mStep(0.1f) {}

        void init(sead::Heap* heap) override {}
        void calc() override;
        void preCalcImpl_(s32 index, ModelScene* scene, bool flag) override {}
        void postCalcImpl_(s32 index, ModelScene* scene) override {}
        void restoreImpl_(s32 index, ModelScene* scene) override {}

        f32 mValue;  // 0x08
        f32 mMin;    // 0x0c
        f32 mMax;    // 0x10
        f32 mStep;   // 0x14
    };

    class AdjustorLPP : public Adjustor {
    public:
        AdjustorLPP() : mEnabled(false), mMin(15.0f), mMax(20.0f) {}

        void init(sead::Heap* heap) override {}
        void calc() override;
        void preCalcImpl_(s32 index, ModelScene* scene, bool flag) override {}
        void postCalcImpl_(s32 index, ModelScene* scene) override {}
        void restoreImpl_(s32 index, ModelScene* scene) override {}

        bool mEnabled;  // 0x08
        f32 mMin;       // 0x0c
        f32 mMax;       // 0x10
    };

    GPUStressAnalyzer();
    virtual ~GPUStressAnalyzer();

    void initialize(sead::Heap* heap);
    void calc(sead::PtrArray<ModelScene>* scenes);

    /// Bit flags describing the analyzer's state; bit 0 is set while it is running.
    u32 getStatusFlags() const { return mStatusFlags; }

    /// True if the light pre-pass adjustor of the current context is enabled.
    bool isLppEnabled() const {
        return (mOptionFlags & 4) != 0 && mContexts[mCurrentIndex].mLPP.mEnabled;
    }

    /// True if the FXAA adjustor is enabled.
    bool isFxaaEnabled() const { return (mOptionFlags & 2) != 0; }

    /// The FXAA adjustment factor the current FXAA adjustor drives.
    f32 getFxaaValue() const { return mContexts[mCurrentIndex].mFXAA.mValue; }

private:
    enum class State {
        Idle = 0,
        Start = 1,
        Up = 2,
        Down = 3,
        Finish = 4,
    };

    enum class MoveDir {
        None = 0,
        Begin = 1,
        Up = 2,
        Down = 3,
        End = 4,
    };

    /// A single history sample recorded by the analyzer.
    struct HistoryEntry {
        u8 flags;       // 0x00
        s8 value;       // 0x01
        s8 lpp;         // 0x02
        s8 fxaa;        // 0x03
        s8 frameScale;  // 0x04
    };

    /// Per-view stress data and adjustors.
    struct Context {
        Context() {
            mPrevState = State::Idle;
            mState = State::Idle;
            mMoveDir = MoveDir::None;
            mFlags = 0;
            for (s32 i = 0; i < 256; i++)
                mHistory[i].flags = 0;
        }

        f32 mValue;                          // 0x00
        f32 mValueDelta;                     // 0x04
        f32 mStressValue;                    // 0x08
        sead::Buffer<Adjustor*> mAdjustors;  // 0x10
        AdjustorFrameScale mFrameScale;      // 0x20
        AdjustorFXAA mFXAA;                  // 0x40
        AdjustorLPP mLPP;                    // 0x58
        State mPrevState;                    // 0x70
        State mState;                        // 0x74
        MoveDir mMoveDir;                    // 0x78
        u8 mFlags;                           // 0x7c
        HistoryEntry mHistory[256];          // 0x7d
        s32 mHistoryIndex;                   // 0x580
        u8 _584[4];                          // 0x584
    };
    KSYS_CHECK_SIZE_NX150(Context, 0x588);

    sead::Buffer<Context> mContexts;  // 0x08
    s32 mCurrentIndex;                // 0x18
    u32 mStatusFlags;                 // 0x1c
    u32 mOptionFlags;                 // 0x20
    f32 mTargetValue;                 // 0x24
    f32 mThreshold;                   // 0x28
    f32 mRate;                        // 0x2c
    f32 _30;                          // 0x30 (not read by the decompiled code yet)
    f32 _34;                          // 0x34 (not read by the decompiled code yet)
    f32 _38;                          // 0x38 (not read by the decompiled code yet)
};
KSYS_CHECK_SIZE_NX150(GPUStressAnalyzer, 0x40);

}  // namespace gsys
