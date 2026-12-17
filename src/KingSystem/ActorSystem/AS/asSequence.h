#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::as {

// One entry in AnimSequence's sequence pool.
class Sequence {
    friend class ASList;

public:
    Sequence();
    ~Sequence();

    /// Whether the animation on this sequence is currently being played.
    bool isPlaying() const;

    /// Whether the animation on this sequence has finished playing.
    /// The body (0x7101162fe8) has not been decompiled yet; only its signature is known.
    bool isFinished() const;

    /// Sets the amount of the model effect applied to the sequence's animation.
    void setModelEffectAmount(f32 amount);

    /// Sets the frame of the sequence's animation.
    void setFrame(f32 frame);

    /// Returns the name of the AS assigned to this sequence, or an empty string if no animation
    /// object is bound.
    const sead::SafeString& getASName() const;

private:
    void* mSkeletalAnm = nullptr;  // 0x00
    void* _8 = nullptr;            // 0x08
    f32 _10 = 1.0f;                // 0x10
    void* mAnimObj = nullptr;      // 0x18
    void* _20 = nullptr;           // 0x20
    void* _28 = nullptr;           // 0x28
    f32 _30 = 1.0f;                // 0x30
    f32 _34 = 1.0f;                // 0x34
    void* _38 = nullptr;           // 0x38
    /// Animation state flags; bit 0 is set once the animation has finished.
    u32 mFlags = 0;       // 0x40
    u16 _44 = 1;          // 0x44
    void* _48 = nullptr;  // 0x48
    void* _50 = nullptr;  // 0x50
    void* _58 = nullptr;  // 0x58
    void* _60 = nullptr;  // 0x60
    void* _68 = nullptr;  // 0x68
    void* _70 = nullptr;  // 0x70
    void* _78 = nullptr;  // 0x78
    u32 _80 = 0;          // 0x80
    f32 _84 = 1.0f;       // 0x84
    void* _88 = nullptr;  // 0x88
    void* _90 = nullptr;  // 0x90
};
static_assert(sizeof(Sequence) == 0x98);

}  // namespace ksys::as
