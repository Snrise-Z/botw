#pragma once

#include "KingSystem/System/UI/ui2dAnimTransform.h"

// Declaration for the (not yet decompiled) eui animation player used by the UI code.

namespace eui {

/// An animation player for a layout pane or material.
class Animator : public nn::ui2d::AnimTransform {
public:
    enum class PlayType : s32;

    Animator();
    ~Animator() override;

    void UpdateFrame(f32 frame) override;
    void SetEnabled(bool enabled) override;

    virtual void Play(PlayType type, f32 frame);
    virtual void PlayAuto(f32 frame);
    virtual void PlayFromCurrent(PlayType type, f32 frame);
    virtual void Stop(f32 frame);
    virtual void StopCurrent();
    virtual void StopAtMin();
    virtual void StopAtMax();

    const char* mAnimName;  // 0x60
};

}  // namespace eui
