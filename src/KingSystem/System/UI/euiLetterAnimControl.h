#pragma once

#include <basis/seadTypes.h>
#include <prim/seadDelegate.h>
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadMessageSetBase.h"

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;
class MessageString;
class TextBoxEx;

/// Control that reveals its text one character at a time. The wait, speed and choice tags
/// embedded in the message drive the animation.
class LetterAnimControl : public ControlBase {
public:
    LetterAnimControl();
    ~LetterAnimControl() override;

    NN_RUNTIME_TYPEINFO(ControlBase)

    const char* getClassName() const override;
    void Update(f32 dt) override;

    void initialize(sead::Heap* heap, TextBoxEx* text_box, LayoutEx* layout);
    void reset();
    void start();
    void setSpeed(f32 speed);
    void flush();
    void flushAllowWait();
    bool changeText(const char16_t* text, u16 length, u32 page);
    bool changeText(const MessageString& message, u32 page);
    void setAppTagCallback(sead::IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>* callback);
    void setChoiceExcludeCallback(sead::IDelegate2R<const char16_t*, u16, bool>* callback);

private:
    /// Finds the choice whose stored key equals @a value and stores its index in @a result.
    void searchChoice_(u8& result, u8 value) const {
        for (u32 i = 0; i < mChoiceCount; ++i) {
            if (mChoiceIndices[i % 4] == value)
                result = static_cast<u8>(i);
        }
    }

    TextBoxEx* mTextBox;  // 0x28
    /// A copy of the text the animation runs on, taken from the text box after preprocessing.
    char16_t* mSourceText;  // 0x30
    /// Scratch buffer the text with the generated alpha tags is composed in.
    char16_t* mWorkText;  // 0x38
    /// Current animation speed in characters per second.
    f32 mSpeed;  // 0x40
    /// Speed restored when the animation ends.
    f32 mBaseSpeed;  // 0x44
    /// Animation time at which the character at mRevealedCount has to be revealed.
    f32 mCharTime;  // 0x48
    /// Remaining time of a wait tag. The animation is paused while it is positive.
    f32 mWaitTime;  // 0x4c
    /// Remaining time of the auto-wait tag.
    f32 mAutoWaitTime;  // 0x50
    /// Animation progress relative to mCharTime.
    f32 mProgress;  // 0x54
    /// Number of characters that have been revealed completely.
    u16 mRevealedCount;  // 0x58
    /// Number of characters the text box can hold, including the room for alpha tags.
    u16 mBufferLength;  // 0x5a
    /// Length of the text the animation runs on.
    u16 mTextLength;  // 0x5c
    bool mPlaying;    // 0x5e
    /// Bit 0: an auto-wait tag is active, bit 1: a wait tag is active.
    u8 mFlags;  // 0x5f
    /// Whether the animation is flushing. 1: as soon as possible, 2: immediately.
    u8 mFlushState;  // 0x60
    /// Number of valid entries in mChoicePositions and mChoiceIndices.
    u8 mChoiceCount;  // 0x61
    /// Index of the choice to skip to, or 0.
    u8 mSkipChar;  // 0x62
    /// Index of the first character after the choice tag, or 0xff.
    u8 mAfterTagChar;  // 0x63
    /// Keys of the choices the tagged text offers.
    u8 mChoiceIndices[4];  // 0x64
    /// Positions the choices start at.
    u16 mChoicePositions[4];  // 0x68
    /// Called for the tags that the control does not handle itself.
    sead::IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>* mAppTagCallback;  // 0x70
    /// Called for every choice to decide whether it is excluded.
    sead::IDelegate2R<const char16_t*, u16, bool>* mChoiceExcludeCallback;  // 0x78
};
KSYS_CHECK_SIZE_NX150(LetterAnimControl, 0x80);

}  // namespace eui
