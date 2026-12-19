#pragma once

#include <nn/font/nnFontTextWriterBase.h>
#include <nn/util/util_IntrusiveList.h>
#include <prim/seadDelegate.h>
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/nnFontWordWrapCallback.h"
#include "KingSystem/System/UI/ui2dTextBox.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
template <typename T>
class MessageSet;
}  // namespace sead

namespace eui {

class LayoutEx;

/// A text box with additional eui features such as message strings, word wrapping and letter
/// animation.
class TextBoxEx : public nn::ui2d::TextBox {
public:
    using ControlList = nn::util::IntrusiveList<
        ControlBase,
        nn::util::IntrusiveListMemberNodeTraits<ControlBase, &ControlBase::m_Link, ControlBase>>;

    /// Callback that finds the position at which a line has to be broken.
    class WordWrapCallback : public nn::ui2d::TextBox::WordWrapCallback {
    public:
        explicit WordWrapCallback(nn::font::TextWriterBase<u16>* writer) : mWriter(writer) {}

        const u16* GetLineBreakLimit(const u16* begin, const u16* end) override;

    private:
        nn::font::TextWriterBase<u16>* mWriter;  // 0x08
    };

    TextBoxEx(const nn::ui2d::ResTextBox* res, const nn::ui2d::ResTextBox* res2,
              const nn::ui2d::BuildArgSet& args, nn::ui2d::TextBox::InitializeStringParam* param);
    TextBoxEx(const TextBoxEx& other, LayoutEx* layout);
    ~TextBoxEx() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::TextBox)

    void InitializeString(nn::ui2d::BuildResultInformation* result_info, nn::gfx::Device* device,
                          const nn::ui2d::BuildArgSet& args,
                          const nn::ui2d::TextBox::InitializeStringParam& param) override;

    s32 setMessageString(const MessageString& message, void* context);
    s32 setMessageStringWithPage(const MessageString& message, bool* out, u32 page, bool arg,
                                 void* context);
    s32 setStringWithPage(const char16_t* str, u16 length, bool* out, u32 page, bool arg,
                          void* context);
    s32 SetString(const u16* str, u16 length) override;
    s32 SetString(const u16* str, u16 length, u16 capacity) override;
    virtual s32 setStringNoPreproces(const char16_t* str, u16 length);
    void processAppTag(sead::IDelegate1<const sead::MessageSet<char16_t>::TagInfo*>* delegate);

    bool
    InitializeStringWithTextSearcherInfo(nn::gfx::Device* device, const nn::ui2d::BuildArgSet& args,
                                         const nn::ui2d::TextSearcher::TextInfo& info) override;

    void setTextOverWarningMargin(f32 margin);

    virtual s32 doSetString_(const char16_t* str, u16 length, bool* out, s32 arg, bool flag,
                             void* context);
    virtual s32 doPreprocess_(sead::BufferedSafeStringBase<char16_t>* out, u32* out_length,
                              u32* line_count, const char16_t* str, u32 length, s32 arg, bool flag,
                              void* context);
    virtual void adjustText_(LayoutEx* layout);
    virtual bool getTextAdjustMinScale_(f32* scale);
    virtual bool isWordwrapOn_();
    virtual bool isTextChangeOn_() const;
    virtual bool getLetterAnimSpeed_(f32* speed);
    virtual void createLetterAnimControl_(ControlList* controls, LayoutEx* layout);
};

}  // namespace eui
