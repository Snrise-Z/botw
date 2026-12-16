#include "KingSystem/System/UI/euiLetterAnimControl.h"

#include <cstring>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <nn/font/nnFontFontBase.h>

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

// NON_MATCHING: codegen only. The compiler picks a different stack frame, register allocation and
// loop unrolling (the choice search and the tag switch are peeled differently); the processed tags
// and the text set on the text box are identical.
void LetterAnimControl::Update(f32 dt) {
    if ((mFlags & 1) != 0 && mAutoWaitTime > 0.0f)
        mAutoWaitTime = sead::Mathf::clampMin(mAutoWaitTime - dt, 0.0f);

    if (mTextBox == nullptr)
        return;
    if (!mPlaying)
        return;

    if (mWaitTime > 0.0f) {
        if (mFlushState != 2) {
            mWaitTime = sead::Mathf::clampMin(mWaitTime - dt, 0.0f);
            return;
        }
        mWaitTime = 0.0f;
    }

    if (mRevealedCount >= mTextLength) {
        mTextBox->setStringNoPreproces(mSourceText, mTextLength);
        mRevealedCount = mTextLength;
        mPlaying = false;
        mFlushState = 0;
        mSpeed = mBaseSpeed;
        return;
    }

    mProgress += mSpeed * dt;

    f32 charTime = mCharTime;
    u32 index = mRevealedCount;

    while (index < mTextLength) {
        const char16_t c = mSourceText[index];
        f32 nextTime = charTime;
        u32 nextIndex;

        if ((c | 1) != 0xf) {
            if (c >= 0x20) {
                nn::font::FontBase* font = mTextBox->GetFont();
                nextTime =
                    charTime + static_cast<f32>(font->GetCharWidth(c)) + mTextBox->GetCharSpacing();
            }
            nextIndex = index + 1;
        } else {
            const auto* tag =
                reinterpret_cast<const sead::MessageSet<char16_t>::TagInfo*>(&mSourceText[index]);
            const char16_t* next;
            if (c == 0xf) {
                next = &mSourceText[index] + 3;
            } else if (c == 0xe) {
                next = reinterpret_cast<const char16_t*>(reinterpret_cast<const u8*>(tag) +
                                                         tag->length + 8);
            } else {
                next = &mSourceText[index];
            }

            if (tag->code != 1) {
                if (mAppTagCallback != nullptr)
                    mAppTagCallback->invoke(tag);
            } else {
                const u8* data = tag->data;
                const s32 value = *reinterpret_cast<const s32*>(data);

                switch (tag->type) {
                case 0:
                    mFlags |= 2;
                    if (mFlushState != 2) {
                        mWaitTime = static_cast<f32>(value);
                        mProgress = charTime;
                    }
                    break;
                case 1:
                    mSpeed = sead::Mathf::clampMin(static_cast<f32>(value) * mBaseSpeed, 1.0f);
                    break;
                case 2:
                    if (mFlushState != 2)
                        mFlushState = 1;
                    mWaitTime = 0.0f;
                    break;
                case 3:
                    mFlags |= 1;
                    mAutoWaitTime = static_cast<f32>(value);
                    break;
                case 4:
                case 5:
                case 6:
                case 10: {
                    u32 count;
                    if (tag->type == 4)
                        count = 2;
                    else if (tag->type == 6)
                        count = 4;
                    else if (tag->type == 10)
                        count = 1;
                    else
                        count = 3;

                    mChoiceCount = static_cast<u8>(count);
                    for (u32 i = 0; i < mChoiceCount; ++i) {
                        mChoicePositions[i % 4] = *reinterpret_cast<const u16*>(data + i * 2);
                        mChoiceIndices[i % 4] = static_cast<u8>(i);
                    }

                    if (mChoiceCount > 1) {
                        mSkipChar = data[mChoiceCount * 2];
                        const u8 after = data[mChoiceCount * 2 + 1];
                        mAfterTagChar = after < mChoiceCount ? after : 0xff;
                    } else {
                        mAfterTagChar = 0xff;
                    }
                    break;
                }
                case 8:
                case 9: {
                    const u32 entryCount = tag->type == 8 ? 4 : 8;
                    mChoiceCount = 0;

                    u32 offset = 0;
                    for (u32 i = 0; i < entryCount; ++i) {
                        const s16 choice = *reinterpret_cast<const s16*>(data + offset);
                        const u16 strLength = *reinterpret_cast<const u16*>(data + offset + 2);
                        const u32 nextOffset = offset + strLength + 4;

                        if (choice >= 0 && mChoiceCount < 4) {
                            bool exclude = false;
                            if (strLength != 0 && mChoiceExcludeCallback != nullptr)
                                exclude = mChoiceExcludeCallback->invoke(
                                    reinterpret_cast<const char16_t*>(data + offset + 4),
                                    static_cast<u16>(strLength / 2));

                            if (!exclude) {
                                const u32 slot = mChoiceCount % 4;
                                mChoicePositions[slot] = static_cast<u16>(choice);
                                mChoiceIndices[slot] = static_cast<u8>(i);
                                ++mChoiceCount;
                            }
                        }

                        offset = nextOffset;
                    }

                    mSkipChar = 0;
                    if (mChoiceCount == 0) {
                        mAfterTagChar = 0xff;
                    } else {
                        searchChoice_(mSkipChar, data[offset]);
                        mAfterTagChar = 0xff;
                        searchChoice_(mAfterTagChar, data[offset + 1]);
                    }
                    break;
                }
                default:
                    if (tag->type > 10 && mAppTagCallback != nullptr)
                        mAppTagCallback->invoke(tag);
                    break;
                }
            }

            nextIndex = static_cast<u32>(next - mSourceText);
        }

        if (mWaitTime > 0.0f) {
            memcpy(mWorkText, mSourceText, static_cast<size_t>(nextIndex) * 2);
            char16_t* out = TagProcessor::setAlphaTag(mWorkText + nextIndex, false, 0);
            memcpy(out, mSourceText + nextIndex, static_cast<size_t>(mTextLength - nextIndex) * 2);
            mTextBox->setStringNoPreproces(mWorkText, static_cast<u16>(mTextLength + 5));
            mCharTime = charTime;
            mRevealedCount = static_cast<u16>(nextIndex);
            return;
        }

        if (mProgress > nextTime || c < 0x20 || mFlushState != 0) {
            charTime = nextTime;
            index = nextIndex;
            continue;
        }

        f32 fade = 1.0f - (nextTime - mProgress) / (nextTime - charTime);
        fade = sead::Mathf::clamp(fade, 0.0f, 1.0f);

        memcpy(mWorkText, mSourceText, static_cast<size_t>(index) * 2);
        char16_t* out = TagProcessor::setAlphaTag(mWorkText + index, false,
                                                  static_cast<u8>(static_cast<s32>(fade * 255.0f)));
        *out++ = c;
        out = TagProcessor::setAlphaTag(out, false, 0);
        memcpy(out, mSourceText + index + 1, static_cast<size_t>(mTextLength - index - 1) * 2);
        mTextBox->setStringNoPreproces(mWorkText, static_cast<u16>(mTextLength + 10));

        if (index > mRevealedCount) {
            mCharTime = charTime;
            mRevealedCount = static_cast<u16>(index);
        }
        return;
    }

    mTextBox->setStringNoPreproces(mSourceText, mTextLength);
    mRevealedCount = mTextLength;
    mPlaying = false;
    mFlushState = 0;
    mSpeed = mBaseSpeed;
}

}  // namespace eui
