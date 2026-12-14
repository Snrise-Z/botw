#include "KingSystem/System/UI/euiTextBoxEx.h"

#include <gfx/nin/seadGraphicsNvn.h>
#include <gfx/seadGraphics.h>
#include <limits>
#include <math/seadMathCalcCommon.h>
#include <new>
#include <nn/ui2d/ui2d_Layout.h>

#include <nn/font/nnFontFontBase.h>
#include <nn/font/nnFontWordWrapConfig.h>
#include <nn/font/nnFontWordWrapping.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include "KingSystem/System/UI/ui2dBuildArgSet.h"

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiLetterAnimControl.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiTagProcessor.h"
#include "KingSystem/System/UI/euiTextSearcher.h"
#include "KingSystem/System/UI/nnFontTagProcessorBase.h"

namespace eui {

namespace {

/// Allocates memory in the layout's pool. The SDK header declares
/// nn::ui2d::Layout::AllocateMemory as returning void, but it returns the allocated memory.
void* allocateLayoutMemory(size_t size, size_t alignment) {
    typedef void (*AllocateDeclared)(size_t, size_t);
    typedef void* (*AllocateFunction)(size_t, size_t);
    AllocateFunction allocate = reinterpret_cast<AllocateFunction>(
        static_cast<AllocateDeclared>(&nn::ui2d::Layout::AllocateMemory));
    return allocate(size, alignment);
}

}  // namespace

// NON_MATCHING: the compiler produces a slightly shorter sequence when folding the changed flag
// into the text flags byte, but the resulting flags and tag processor pointer are identical.
TextBoxEx::TextBoxEx(const nn::ui2d::ResTextBox* res, const nn::ui2d::ResTextBox* res2,
                     const nn::ui2d::BuildArgSet& args,
                     nn::ui2d::TextBox::InitializeStringParam* param)
    : nn::ui2d::TextBox(nullptr,
                        static_cast<sead::GraphicsNvn*>(sead::Graphics::instance())->getDevice(),
                        param, res, res2, args) {
    mTextFlags = static_cast<u8>(mTextFlags & ~0x40);

    const eui::TextSearcher* searcher = static_cast<const eui::TextSearcher*>(args.mTextSearcher);
    nn::font::TagProcessorBase<u16>* tag_processor = searcher->getTagProcessor();
    const bool changed = mTagProcessor != tag_processor;
    mTextFlags = static_cast<u8>((mTextFlags & ~0x04) | (changed ? 0x04 : 0));
    if (changed)
        mTagProcessor = tag_processor;

    if (FindExtUserDataByName("LetterAnimOn") != nullptr)
        param->length += 0xa;
}

TextBoxEx::TextBoxEx(const TextBoxEx& other, LayoutEx* layout)
    : nn::ui2d::TextBox(other,
                        static_cast<sead::GraphicsNvn*>(sead::Graphics::instance())->getDevice()) {
    Screen* screen = layout->mScreen;
    if (screen != nullptr) {
        const nn::ui2d::ResExtUserData* data = FindExtUserDataByName("LetterAnimOn");
        if (data != nullptr) {
            const f32 speed = *reinterpret_cast<const f32*>(data->getData());

            void* memory = allocateLayoutMemory(sizeof(LetterAnimControl), 4);
            auto* control = static_cast<LetterAnimControl*>(memory);
            if (memory != nullptr)
                control = new (memory) LetterAnimControl();
            control->initialize(GetNwAllocatorHeap(), this, layout);
            control->setSpeed(speed);
            screen->addControl(control);
        }
    }
}

TextBoxEx::~TextBoxEx() = default;

void TextBoxEx::InitializeString(nn::ui2d::BuildResultInformation* result_info,
                                 nn::gfx::Device* device, const nn::ui2d::BuildArgSet& args,
                                 const nn::ui2d::TextBox::InitializeStringParam& param) {
    nn::ui2d::TextBox::InitializeString(result_info, device, args, param);
    adjustText_(static_cast<LayoutEx*>(args.mLayout));
}

s32 TextBoxEx::setMessageString(const MessageString& message, void* context) {
    return doSetString_(message.mString, static_cast<u16>(message.mLength), nullptr, -1, false,
                        context);
}

s32 TextBoxEx::setMessageStringWithPage(const MessageString& message, bool* out, u32 page, bool arg,
                                        void* context) {
    return doSetString_(message.mString, static_cast<u16>(message.mLength), out,
                        static_cast<s32>(page), arg, context);
}

s32 TextBoxEx::setStringWithPage(const char16_t* str, u16 length, bool* out, u32 page, bool arg,
                                 void* context) {
    return doSetString_(str, length, out, static_cast<s32>(page), arg, context);
}

// NON_MATCHING: the compiler defers loading the virtual method pointer until after the length
// loop instead of hoisting it before the loop, but the computed length and target are identical.
s32 TextBoxEx::SetString(const u16* str, u16 length) {
    s32 len = 0;
    if (str[0] != 0) {
        do {
            ++len;
        } while (str[len] != 0);
    }
    return SetString(str, length, static_cast<u16>(len));
}

s32 TextBoxEx::SetString(const u16* str, u16 length, u16 capacity) {
    return doSetString_(reinterpret_cast<const char16_t*>(str), capacity, nullptr, -1, false,
                        nullptr);
}

s32 TextBoxEx::setStringNoPreproces(const char16_t* str, u16 length) {
    if (str == nullptr)
        return nn::ui2d::TextBox::SetString(
            reinterpret_cast<const u16*>(sead::SafeStringBase<char16_t>::cEmptyString.cstr()), 0,
            0);
    return nn::ui2d::TextBox::SetString(reinterpret_cast<const u16*>(str), 0, length);
}

void TextBoxEx::processAppTag(
    sead::IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>* delegate) {
    ProcessMessageAppTag(MessageString(static_cast<s32>(mStringLength), mString), delegate);
}

// NON_MATCHING: the compiler assigns the parameters to different callee-saved registers and keeps
// one fewer floating-point value live, and it lowers the float-to-int conversions with a
// round-to-minus-infinity instruction instead of the original's truncate-and-correct sequence;
// the control flow and computed lengths are identical.
bool TextBoxEx::InitializeStringWithTextSearcherInfo(nn::gfx::Device* device,
                                                     const nn::ui2d::BuildArgSet& args,
                                                     const nn::ui2d::TextSearcher::TextInfo& info) {
    const bool letter_anim = getLetterAnimSpeed_(nullptr);

    s32 height_lines = 0;
    s32 area_lines = 0;
    s32 extra_length = 0;
    if (isTextChangeOn_()) {
        const f32 box_height = GetSize().height - mFontSize.height;
        if (box_height >= 0.0f)
            height_lines = static_cast<s32>(box_height / (mFontSize.height + mLineSpacing)) + 1;
        else
            height_lines = 1;

        f32 char_width = mFontSize.width * 0.4f;
        f32 min_scale = 0.0f;
        if (getTextAdjustMinScale_(&min_scale))
            char_width *= min_scale;

        s32 width_lines;
        const f32 box_width = GetSize().width - char_width;
        if (box_width >= 0.0f)
            width_lines = static_cast<s32>(box_width / (char_width + mCharSpacing)) + 1;
        else
            width_lines = 1;

        area_lines = height_lines * width_lines;
        extra_length = area_lines * 2 + (letter_anim ? 10 : 0);
    }

    if (info.mString != nullptr) {
        sead::WFixedSafeString<2048> buffer;
        u32 out_length = 0;
        u32 line_count = 0;
        doPreprocess_(&buffer, &out_length, &line_count, info.mString,
                      static_cast<u32>(info.mLength), -1, false, nullptr);
        if (out_length == 0 || line_count == 0) {
            out_length = 1;
            line_count = 1;
        }

        u32 buffer_length = static_cast<u32>(out_length) + (letter_anim ? 10 : 0);
        buffer_length = sead::Mathu::max(buffer_length, static_cast<u32>(info.mPage));
        buffer_length = sead::Mathu::max(buffer_length, static_cast<u32>(extra_length));
        u32 buffer_capacity =
            sead::Mathu::max(static_cast<u32>(line_count), static_cast<u32>(info.mPage));
        buffer_capacity = sead::Mathu::max(buffer_capacity, static_cast<u32>(area_lines));
        if (info.mMessageIndex >= 1) {
            buffer_length =
                sead::Mathu::max(buffer_length, static_cast<u32>(info.mMessageIndex) * 2);
            buffer_capacity =
                sead::Mathu::max(buffer_capacity, static_cast<u32>(info.mMessageIndex));
        }

        AllocateStringBuffer(device, static_cast<u16>(buffer_length),
                             static_cast<u16>(buffer_capacity));
        nn::ui2d::TextBox::SetString(reinterpret_cast<const u16*>(buffer.cstr()), 0,
                                     static_cast<u16>(out_length));
        return true;
    }

    if (extra_length != 0) {
        if (info.mMessageIndex >= 1) {
            const u32 length = static_cast<u32>(info.mMessageIndex) * 2 + (letter_anim ? 10 : 0);
            extra_length =
                static_cast<s32>(sead::Mathu::max(static_cast<u32>(extra_length), length));
            area_lines = sead::Mathi::max(area_lines, info.mMessageIndex);
        }
        AllocateStringBuffer(device, static_cast<u16>(extra_length), static_cast<u16>(area_lines));
    }
    return false;
}

s32 TextBoxEx::doSetString_(const char16_t* str, u16 length, bool* out, s32 arg, bool flag,
                            void* context) {
    if (str == nullptr) {
        if (out != nullptr)
            *out = false;
        return nn::ui2d::TextBox::SetString(
            reinterpret_cast<const u16*>(sead::SafeStringBase<char16_t>::cEmptyString.cstr()), 0,
            0);
    }

    sead::WFixedSafeString<2048> buffer;
    u32 out_length = 0;
    u32 line_count = 0;

    const s32 preprocessed =
        doPreprocess_(&buffer, &out_length, &line_count, str, length, arg, flag, context);
    if (out != nullptr)
        *out = preprocessed == 1;

    const s32 result = nn::ui2d::TextBox::SetString(reinterpret_cast<const u16*>(buffer.cstr()), 0,
                                                    static_cast<u16>(out_length));
    adjustText_(nullptr);
    return result;
}

// NON_MATCHING: the compiler assigns the parameters to different callee-saved registers and lays
// the stack frame out differently, and it lowers the float-to-int conversions with a
// round-to-minus-infinity instruction instead of the original's truncate-and-correct sequence;
// the control flow and computed line counts are identical.
s32 TextBoxEx::doPreprocess_(sead::BufferedSafeStringBase<char16_t>* out, u32* out_length,
                             u32* line_count, const char16_t* str, u32 length, s32 arg, bool flag,
                             void* context) {
    s32 max_line_count = 1;
    const f32 excess = GetSize().height - mFontSize.height;
    if (excess >= 0.0f)
        max_line_count = static_cast<s32>(excess / (mFontSize.height + mLineSpacing)) + 1;

    if (!isWordwrapOn_())
        return mTagProcessor->Preprocess(reinterpret_cast<u16*>(out->getBuffer()), out_length,
                                         line_count, static_cast<u32>(out->getBufferSize()),
                                         reinterpret_cast<const u16*>(str), length, arg,
                                         max_line_count, flag, context);

    sead::WFixedSafeString<2048> buffer;
    u32 buffer_length = 0;
    const s32 result = mTagProcessor->Preprocess(
        reinterpret_cast<u16*>(buffer.getBuffer()), &buffer_length, line_count, 2048,
        reinterpret_cast<const u16*>(str), length, arg, max_line_count, flag, context);

    nn::font::TextWriterBase<u16> writer;
    SetupTextWriter(&writer);
    writer.mWidthLimit = GetSize().width;
    WordWrapCallback callback(&writer);
    const nn::font::WordWrapConfig config{max_line_count};
    nn::font::WordWrapping::CalculateWordWrapping(
        out_length, reinterpret_cast<u16*>(out->getBuffer()),
        static_cast<u32>(out->getBufferSize()), reinterpret_cast<const u16*>(buffer.getBuffer()),
        buffer_length, callback, config);
    return result;
}

const u16* TextBoxEx::WordWrapCallback::GetLineBreakLimit(const u16* str, const u16* str_end) {
    return mWriter->FindPosOfWidthLimit(str, static_cast<s32>(str_end - str));
}

// NON_MATCHING: the compiler assigns the locals to different callee-saved registers and lays the
// stack frame out differently, but the computed sizes and flags are identical.
void TextBoxEx::adjustText_(LayoutEx* layout) {
    if (mStringLength == 0)
        return;
    if (GetFont() == nullptr)
        return;

    f32 min_scale = 0.0f;
    if (!getTextAdjustMinScale_(&min_scale))
        return;

    if (layout == nullptr && IsLocationAdjust()) {
        const nn::ui2d::ResExtUserData* data = FindExtUserDataByName("TextScaleOn");
        nn::ui2d::Size size = mFontSize;
        if (data != nullptr && data->dataLength == 2) {
            const f32 scale =
                *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(data->getData()) + 4);
            size.width = static_cast<f32>(GetFont()->GetFontWidth()) * scale;
        } else {
            size.width = static_cast<f32>(GetFont()->GetFontWidth()) *
                         (mFontSize.height / static_cast<f32>(GetFont()->GetFontHeight()));
        }
        SetFontSize(size);
    }

    f32 string_width = 0.0f;
    if (mStringLength != 0 && GetFont() != nullptr) {
        nn::font::TextWriterBase<u16> writer;
        SetupTextWriter(&writer);
        writer.mWidthLimit = std::numeric_limits<f32>::max();
        string_width = writer.CalculateStringWidth(reinterpret_cast<const u16*>(mString),
                                                   static_cast<s32>(mStringLength));
    }

    if (string_width <= GetSize().width)
        return;

    f32 scale = GetSize().width / string_width;
    if (scale < min_scale)
        scale = min_scale;
    nn::ui2d::Size size = mFontSize;
    size.width = scale * mFontSize.width;
    SetFontSize(size);
    SetLocationAdjust(true);
    SetGlobalMatrixDirty(true);
}

bool TextBoxEx::getTextAdjustMinScale_(f32* scale) {
    const nn::ui2d::ResExtUserData* data = FindExtUserDataByName("TextScaleOn");
    if (data == nullptr)
        return false;
    if (scale != nullptr)
        *scale = *reinterpret_cast<const f32*>(data->getData());
    return true;
}

bool TextBoxEx::isWordwrapOn_() {
    const nn::ui2d::ResExtUserData* data = FindExtUserDataByName("WordwrapOn");
    if (data == nullptr)
        return false;
    return *reinterpret_cast<const u32*>(data->getData()) != 0;
}

// NON_MATCHING: the compiler emits a conditional set instead of a separate branch and constant
// for the boolean result, but the returned value is identical.
bool TextBoxEx::isTextChangeOn_() const {
    if (mResTextInfo == nullptr)
        return false;
    if (*reinterpret_cast<const u8*>(mResTextInfo) != 0x40)
        return false;
    return true;
}

bool TextBoxEx::getLetterAnimSpeed_(f32* speed) {
    const nn::ui2d::ResExtUserData* data = FindExtUserDataByName("LetterAnimOn");
    if (data == nullptr)
        return false;
    if (speed != nullptr)
        *speed = *reinterpret_cast<const f32*>(data->getData());
    return true;
}

void TextBoxEx::createLetterAnimControl_(ControlList* controls, LayoutEx* layout) {
    f32 speed;
    if (!getLetterAnimSpeed_(&speed))
        return;

    void* memory = allocateLayoutMemory(sizeof(LetterAnimControl), 4);
    auto* control = static_cast<LetterAnimControl*>(memory);
    if (memory != nullptr)
        control = new (memory) LetterAnimControl();
    control->initialize(GetNwAllocatorHeap(), this, layout);
    control->setSpeed(speed);
    controls->push_back(*control);
}

void TextBoxEx::setTextOverWarningMargin(f32 margin) {}

}  // namespace eui
