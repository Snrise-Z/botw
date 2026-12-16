#include "KingSystem/System/UI/euiLetterAnimControl.h"

#include <cstring>
#include <heap/seadHeap.h>

#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiTagProcessor.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"

namespace eui {

LetterAnimControl::LetterAnimControl()
    : mTextBox(nullptr), mSourceText(nullptr), mWorkText(nullptr), mSpeed(0.0f), mBaseSpeed(0.0f),
      mCharTime(0.0f), mWaitTime(0.0f), mAutoWaitTime(0.0f), mProgress(0.0f), mRevealedCount(0),
      mBufferLength(0), mTextLength(0), mPlaying(false), mFlags(0), mFlushState(0), mChoiceCount(0),
      mSkipChar(0), mAfterTagChar(0xff), mChoiceIndices{}, mChoicePositions{},
      mAppTagCallback(nullptr), mChoiceExcludeCallback(nullptr) {}

LetterAnimControl::~LetterAnimControl() = default;

const char* LetterAnimControl::getClassName() const {
    return "LetterAnimControl";
}

void LetterAnimControl::setAppTagCallback(
    sead::IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>* callback) {
    mAppTagCallback = callback;
}

void LetterAnimControl::setChoiceExcludeCallback(
    sead::IDelegate2R<const char16_t*, u16, bool>* callback) {
    mChoiceExcludeCallback = callback;
}

/// Composes the text box's string from mSourceText and applies it. The whole text is copied after
/// the alpha tag generated for its beginning, so the text box shows it.
void LetterAnimControl::reset() {
    mPlaying = false;
    mCharTime = 0.0f;
    mRevealedCount = 0;
    mAutoWaitTime = 0.0f;
    mProgress = 0.0f;
    mFlags = static_cast<u8>(mFlags & ~3);
    mChoiceCount = 0;

    char16_t* out = TagProcessor::setAlphaTag(mWorkText, false, 0);
    memcpy(out, mSourceText, static_cast<size_t>(mTextLength) * 2);
    mTextBox->setStringNoPreproces(mWorkText, static_cast<u16>(mTextLength + 5));
}

// NON_MATCHING: codegen only. The compiler computes the masked shift used for the allocation size
// with a different instruction and schedules the text box, name and layout stores differently; the
// sizes passed to the heap and the stored values are identical.
void LetterAnimControl::initialize(sead::Heap* heap, TextBoxEx* text_box, LayoutEx* layout) {
    if (static_cast<u16>(text_box->GetStringBufferLength()) < text_box->GetStringLength() + 10)
        return;

    mTextBox = text_box;
    mName = text_box->GetName();
    mLayout = layout;
    mBufferLength = static_cast<u16>(text_box->GetStringBufferLength());
    mTextLength = text_box->GetStringLength();

    mSourceText = static_cast<char16_t*>(heap->alloc(mBufferLength * 2, 8));
    memcpy(mSourceText, text_box->GetString(), static_cast<size_t>(mTextLength) * 2);

    mWorkText = static_cast<char16_t*>(heap->alloc(mBufferLength * 2, 8));

    reset();
}

void LetterAnimControl::start() {
    mPlaying = true;
}

void LetterAnimControl::setSpeed(f32 speed) {
    mSpeed = speed;
    mBaseSpeed = speed;
}

void LetterAnimControl::flush() {
    mFlushState = 2;
}

void LetterAnimControl::flushAllowWait() {
    if (mFlushState != 2)
        mFlushState = 1;
}

// NON_MATCHING: codegen only. The compiler schedules the mFlags and mChoiceCount resets of the
// inlined reset() in the opposite order; the stored values are identical.
bool LetterAnimControl::changeText(const char16_t* text, u16 length, u32 page) {
    bool out = false;
    mTextLength =
        static_cast<u16>(mTextBox->setStringWithPage(text, length, &out, page, true, nullptr));

    if (static_cast<u16>(mTextBox->GetStringBufferLength()) < mTextBox->GetStringLength() + 10) {
        mSourceText[0] = 0;
        mTextLength = 0;
        reset();
        return false;
    }

    memcpy(mSourceText, mTextBox->GetString(), static_cast<size_t>(mTextLength) * 2);
    reset();
    return out;
}

bool LetterAnimControl::changeText(const MessageString& message, u32 page) {
    return changeText(message.mString, static_cast<u16>(message.mLength), page);
}

}  // namespace eui
