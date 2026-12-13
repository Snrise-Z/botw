#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include "KingSystem/System/UI/ui2dAnimTransform.h"
#include "KingSystem/Utils/Types.h"
#include "nn/ui2d/ui2d_AnimResource.h"
#include "nn/ui2d/ui2d_GroupContainer.h"

namespace eui {

class LayoutEx;
class Screen;

/// An animation player for a layout pane or material.
class Animator : public nn::ui2d::AnimTransform {
public:
    enum PlayType : s32 {
        /// Play once and stop at the end.
        Once = 0,
        /// Loop by wrapping around at the ends.
        Loop = 1,
        /// Reverse direction at the ends.
        PingPong = 2,
    };

    Animator();
    ~Animator() override;

    static const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfoStatic() {
        static const nn::font::detail::RuntimeTypeInfo s_TypeInfo(
            nn::ui2d::AnimTransform::GetRuntimeTypeInfoStatic());
        return &s_TypeInfo;
    }

    const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const override {
        return GetRuntimeTypeInfoStatic();
    }

    void UpdateFrame(f32 frame) override;
    void SetEnabled(bool enabled) override;

    virtual void Play(PlayType type, f32 rate);
    virtual void PlayAuto(f32 rate);
    virtual void PlayFromCurrent(PlayType type, f32 rate);
    virtual void Stop(f32 frame);
    virtual void StopCurrent();
    virtual void StopAtMin();
    virtual void StopAtMax();

    void SetupBasic(const nn::ui2d::AnimResource& res, LayoutEx* layout, bool make_active);
    void SetupWithGroup(const nn::ui2d::AnimResource& res, LayoutEx* layout, nn::ui2d::Group* group,
                        bool make_active);
    void SetupWithGroupAll(const nn::ui2d::AnimResource& res, LayoutEx* layout,
                           nn::ui2d::GroupContainer* group_container, bool make_active);
    void PlayFromFrame(f32 frame, PlayType type, f32 rate);
    void PlayRandom(PlayType type, f32 rate);
    void Synchronize(const Animator& other);
    void DisableAndEraseFromActiveList();

private:
    /// State bits stored in mFlags. The low nibble is cleared whenever a state transition happens.
    enum Flag : u8 {
        Flag_Finished = 1 << 0,
        Flag_LoopedForward = 1 << 2,
        Flag_LoopedBackward = 1 << 3,
        Flag_SkipFirstFrame = 1 << 4,
        Flag_SoundLink = 1 << 5,

        Flag_StateMask = 0xf0,
    };

    /// Node used by the owning screen's active-animator list. An animator that is not part of the
    /// list links the node to itself.
    struct ActiveListNode {
        ActiveListNode* mPrev;
        ActiveListNode* mNext;
    };

public:
    ActiveListNode mActiveListNode;  // 0x40
    f32 mRate = 0;                   // 0x50
    u16 _54 = 0;                     // 0x54
    u8 mPlayType;                    // 0x56
    u8 mFlags;                       // 0x57
    LayoutEx* mLayout;               // 0x58
    const char* mTagName;            // 0x60
};
KSYS_CHECK_SIZE_NX150(Animator, 0x68);

}  // namespace eui
