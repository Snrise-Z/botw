#pragma once

#include "KingSystem/System/UI/nnFontTagProcessorBase.h"
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) eui tag processor that ksys::ui::TagProcessor
// derives from.

namespace eui {

class MessageMgr;
class FontMgr;

class TagProcessor : public nn::font::TagProcessorBase<unsigned short> {
public:
    NN_RUNTIME_TYPEINFO(nn::font::TagProcessorBase<unsigned short>)

    TagProcessor(MessageMgr* msgMgr, FontMgr* fontMgr);
    ~TagProcessor() override;

    void Process(u32 code, nn::font::PrintContext<unsigned short>* context) override;
    void CalculateRect(nn::font::Rectangle* rect, nn::font::PrintContext<unsigned short>* context,
                       u32 code) override;
    void BeginPrint(nn::font::PrintContext<unsigned short>* context) override;
    void EndPrint(nn::font::PrintContext<unsigned short>* context) override;
    void BeginCalculateRect(nn::font::PrintContext<unsigned short>* context) override;
    void EndCalculateRect(nn::font::PrintContext<unsigned short>* context) override;

protected:
    u64 _8;                   // 0x08
    u64 _10;                  // 0x10
    u64 _18;                  // 0x18
    u64 _20;                  // 0x20
    f32 _28;                  // 0x28
    f32 _2c;                  // 0x2c
    f32 _30;                  // 0x30
    f32 _34;                  // 0x34
    MessageMgr* mMessageMgr;  // 0x38
    FontMgr* mFontMgr;        // 0x40
    /// Whether the base tag processor copies the replacement text of system tags.
    u8 mCopySystemTagText;  // 0x48
};

KSYS_CHECK_SIZE_NX150(TagProcessor, 0x50);

}  // namespace eui
