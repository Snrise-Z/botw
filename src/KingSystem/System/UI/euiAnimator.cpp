#include "KingSystem/System/UI/euiAnimator.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace eui {

// NON_MATCHING: the compiler stores the two zero-initialised fields in a different order; the
// logic is identical.
Animator::Animator() {
    mActiveListNode.mPrev = &mActiveListNode;
    mActiveListNode.mNext = &mActiveListNode;
    mRate = 0;
    mPlayType = PlayType::Once;
    mFlags = Flag_SoundLink;
    mLayout = nullptr;
    mTagName = nullptr;
}

Animator::~Animator() = default;

void Animator::SetupBasic(const nn::ui2d::AnimResource& res, LayoutEx* layout, bool make_active) {
    const char* tag_name = res.GetTagName();
    mLayout = layout;
    mTagName = tag_name;
    SetEnabled(make_active);
}

void Animator::SetupWithGroup(const nn::ui2d::AnimResource& res, LayoutEx* layout,
                              nn::ui2d::Group* group, bool make_active) {
    BindGroup(group);
    const char* tag_name = res.GetTagName();
    mLayout = layout;
    mTagName = tag_name;
    SetEnabled(make_active);
}

void Animator::SetupWithGroupAll(const nn::ui2d::AnimResource& res, LayoutEx* layout,
                                 nn::ui2d::GroupContainer* group_container, bool make_active) {
    const u16 count = res.GetGroupCount();
    for (s32 i = 0; i < count; ++i)
        BindGroup(group_container->FindGroupByName(res.GetGroupArray()[i].mName));

    const char* tag_name = res.GetTagName();
    mLayout = layout;
    mTagName = tag_name;
    SetEnabled(make_active);
}

// NON_MATCHING: purely codegen differences: the compiler encodes two floating-point comparisons
// with equivalent alternative conditions, materialises the negated wait test differently and
// schedules a few stores differently; the logic is identical.
void Animator::Play(PlayType type, f32 rate) {
    if (-static_cast<f32>(GetFrameSize()) > rate || rate > static_cast<f32>(GetFrameSize())) {
        const bool wait = IsWaitData();
        if (type != PlayType::Once || !wait) {
            IsWaitData();
            return;
        }
    }

    const u8 flags = mFlags;
    mPlayType = type;
    mRate = rate;
    mFlags = flags & Flag_StateMask;

    if (rate >= 0) {
        if (flags & Flag_SkipFirstFrame)
            mFrame = GetFrameSize() != 0 ? rate : 0;
        else
            mFrame = 0;
    } else {
        if ((flags & Flag_SkipFirstFrame) && GetFrameSize() != 0)
            mFrame = static_cast<f32>(GetFrameSize()) + rate;
        else
            mFrame = static_cast<f32>(GetFrameSize());
    }

    if (type == PlayType::Once && (mFlags & Flag_SoundLink))
        mLayout->mScreen->invokeSoundLink2AnimPlayEvent_(this, "_play");

    SetEnabled(true);
}

void Animator::PlayAuto(f32 rate) {
    Play(IsLoopData() ? PlayType::Loop : PlayType::Once, rate);
}

// NON_MATCHING: purely codegen differences: the compiler encodes two floating-point comparisons
// with equivalent alternative conditions, materialises the negated wait test differently and
// reorders a couple of loads and stores; the logic is identical.
void Animator::PlayFromCurrent(PlayType type, f32 rate) {
    if (-static_cast<f32>(GetFrameSize()) > rate || rate > static_cast<f32>(GetFrameSize())) {
        const bool wait = IsWaitData();
        if (type != PlayType::Once || !wait) {
            IsWaitData();
            return;
        }
    }

    const u8 flags = mFlags;
    mPlayType = type;
    mRate = rate;
    mFlags = flags & Flag_StateMask;

    if ((flags & Flag_SkipFirstFrame) && GetFrameSize() != 0) {
        if (rate >= 0) {
            if (mFrame < rate)
                mFrame = rate;
        } else {
            const f32 frame = static_cast<f32>(GetFrameSize()) + rate;
            if (frame < mFrame)
                mFrame = frame;
        }
    }

    SetEnabled(true);
}

void Animator::PlayFromFrame(f32 frame, PlayType type, f32 rate) {
    mFrame = frame;
    PlayFromCurrent(type, rate);
}

// NON_MATCHING: purely codegen differences: the random generator is loaded before the frame size
// call and the register allocation differs; the logic is identical.
void Animator::PlayRandom(PlayType type, f32 rate) {
    const u32 max = GetFrameSize() + 1;
    mFrame = static_cast<f32>(sead::GlobalRandom::instance()->getU32(max));
    PlayFromCurrent(type, rate);
}

// NON_MATCHING: purely codegen differences: the play type is passed through an extra temporary and
// the register allocation differs; the logic is identical.
void Animator::Synchronize(const Animator& other) {
    if (other.mRate != 0) {
        const PlayType type = static_cast<PlayType>(other.mPlayType);
        const f32 rate = other.mRate;
        mFrame = other.mFrame;
        PlayFromCurrent(type, rate);
    } else {
        Stop(other.mFrame);
    }
}

void Animator::Stop(f32 frame) {
    mFlags = mFlags & Flag_StateMask;
    mRate = 0;
    mFrame = frame;
    SetEnabled(true);
}

void Animator::StopCurrent() {
    mFlags = mFlags & Flag_StateMask;
    mRate = 0;
    SetEnabled(true);
}

void Animator::StopAtMin() {
    mFlags = mFlags & Flag_StateMask;
    mRate = 0;
    mFrame = 0;
    SetEnabled(true);
}

void Animator::StopAtMax() {
    mRate = 0;
    mFrame = static_cast<f32>(GetFrameSize());
    mFlags = mFlags & Flag_StateMask;
    SetEnabled(true);
}

void Animator::SetEnabled(bool enabled) {
    AnimTransform::SetEnabled(enabled);

    if (enabled) {
        if (mActiveListNode.mNext == &mActiveListNode)
            mLayout->mScreen->setAnimatorActive(this);
    } else {
        mRate = 0;
    }
}

void Animator::DisableAndEraseFromActiveList() {
    AnimTransform::SetEnabled(false);
    mRate = 0;

    if (mActiveListNode.mNext != &mActiveListNode)
        mLayout->mScreen->eraseAnimatorFromActiveList(this);
}

// NON_MATCHING: purely codegen differences: the compiler encodes two floating-point comparisons
// with equivalent alternative conditions and schedules several stores and loads differently; the
// logic is identical.
void Animator::UpdateFrame(f32 dt) {
    mFlags = mFlags & Flag_StateMask;
    if (mRate == 0)
        return;

    f32 frame = mRate * dt + mFrame;

    if (mRate > 0) {
        if (frame < static_cast<f32>(GetFrameSize())) {
            mFrame = frame;
            return;
        }

        switch (mPlayType) {
        case PlayType::Once:
            frame = static_cast<f32>(GetFrameSize());
            mRate = 0;
            mFlags |= Flag_Finished;
            break;
        case PlayType::Loop:
            frame -= static_cast<f32>(GetFrameSize());
            mFlags |= Flag_LoopedForward;
            break;
        case PlayType::PingPong: {
            const f32 frame_size = static_cast<f32>(GetFrameSize());
            frame = frame_size - (frame - static_cast<f32>(GetFrameSize()));
            mRate = -mRate;
            mFlags |= Flag_LoopedForward;
            break;
        }
        }
    } else {
        if (frame > 0) {
            mFrame = frame;
            return;
        }

        switch (mPlayType) {
        case PlayType::Once:
            frame = 0;
            mRate = 0;
            mFlags |= Flag_Finished;
            break;
        case PlayType::Loop:
            frame += static_cast<f32>(GetFrameSize());
            mFlags |= Flag_LoopedBackward;
            break;
        case PlayType::PingPong:
            frame = -frame;
            mRate = -mRate;
            mFlags |= Flag_LoopedBackward;
            break;
        }
    }

    mFrame = frame;
}

}  // namespace eui
