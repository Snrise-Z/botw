#pragma once

#include "KingSystem/System/UI/ui2dAnimTransformBasic.h"

// Declaration for the (not yet decompiled) eui animation player used by the UI code.

namespace eui {

/// An animation player for a layout pane or material.
class Animator : public nn::ui2d::AnimTransformBasic {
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

private:
    u64 _40 = 0;    // 0x40
    u64 _48 = 0;    // 0x48
    f32 mRate = 0;  // 0x50
    u16 _54 = 0;    // 0x54
    u16 _56 = 0;    // 0x56
    u64 _58 = 0;    // 0x58
};

}  // namespace eui
