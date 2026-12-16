#include "KingSystem/System/UI/euiTagProcessor.h"

#include <cstring>
#include <math/seadMathCalcCommon.h>

#include "KingSystem/System/UI/euiFontMgr.h"
#include "KingSystem/System/UI/euiMessageMgr.h"

namespace eui {

/// The escape character that introduces a tag in a message string.
static constexpr char16_t cTagEscape = 0x000e;

// NON_MATCHING: codegen only. The compiler emits the same constant member initializations, but
// merges the zero bytes of the color and font members into wider unaligned stores instead of
// storing every member separately.
TagProcessor::TagProcessor(MessageMgr* msgMgr, FontMgr* fontMgr)
    : mMessageMgr(msgMgr), mFontMgr(fontMgr) {}

void TagProcessor::Process(u32 code, PrintContext* context) {
    process_(static_cast<u16>(code), context, nullptr);
}

void TagProcessor::CalculateRect(nn::font::Rectangle* rect, PrintContext* context, u32 code) {
    process_(static_cast<u16>(code), context, rect);
}

void TagProcessor::EndPrint(PrintContext*) {
    --mDepth;
}

void TagProcessor::EndCalculateRect(PrintContext*) {
    --mDepth;
}

char16_t* TagProcessor::setAlphaTag(char16_t* out, bool flag, u8 alpha) {
    auto* tag = reinterpret_cast<TagInfo*>(out);
    tag->escape = cTagEscape;
    tag->code = 0;
    tag->type = 0x0080;
    tag->length = 2;
    tag->data[0] = !flag;
    tag->data[1] = alpha;
    return out + 5;
}

char16_t* TagProcessor::setSkipTag(char16_t* out, u16 count) {
    auto* tag = reinterpret_cast<TagInfo*>(out);
    tag->escape = cTagEscape;
    tag->code = 0;
    tag->type = 0x0082;
    tag->length = 2;
    *reinterpret_cast<u16*>(tag->data) = count;
    return out + 5;
}

char16_t* TagProcessor::setFitWidthTag(char16_t* out, u16 width, f32 value) {
    auto* tag = reinterpret_cast<TagInfo*>(out);
    tag->escape = cTagEscape;
    tag->code = 0;
    tag->type = 0x0083;
    tag->length = 4;
    auto* data = reinterpret_cast<u16*>(tag->data);
    data[0] = width;
    // The width is stored as a fixed point number with eight fractional bits.
    data[1] = static_cast<u16>(sead::Mathf::round(value * 256.0f));
    return out + 6;
}

char16_t* TagProcessor::setSizeTag(char16_t* out, u16 size) {
    auto* tag = reinterpret_cast<TagInfo*>(out);
    tag->escape = cTagEscape;
    tag->code = 0;
    tag->type = 0x0002;
    tag->length = 2;
    *reinterpret_cast<u16*>(tag->data) = size;
    return out + 5;
}

void TagProcessor::preProcessSystemTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                        u32* line_count, u32 capacity, const char16_t* str,
                                        u32 length, void*) {
    // Nothing is copied for a ruby tag (type 0) unless ruby text is enabled.
    if (info->type == 0 && !(mMessageMgr->mTextRubyOnOff && mCopySystemTagText))
        return;

    if (*out_length + length >= capacity)
        return;

    memcpy(out + *out_length, str, length * 2);
    *out_length += length;

    // The ruby text is not part of the copied text, so count its characters separately.
    if (info->type == 0)
        *line_count += *reinterpret_cast<const u16*>(info->data + 2) / 2;
}

void TagProcessor::preProcessEuiTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                     u32* line_count, u32 capacity, const char16_t* str, u32 length,
                                     void* context) {
    if (info->type == 7) {
        preProcessEuiPictFontTag_(info, out, out_length, line_count, capacity, str, length,
                                  context);
        return;
    }

    if (*out_length + length >= capacity)
        return;

    memcpy(out + *out_length, str, length * 2);
    *out_length += length;
}

// NON_MATCHING: codegen only. The same tags are written, but the compiler schedules the stores and
// the materialization of the tag header constant in a different order.
void TagProcessor::preProcessEuiPictFontTag_(const TagInfo* info, char16_t* out, u32* out_length,
                                             u32* line_count, u32 capacity, const char16_t*, u32,
                                             void*) {
    if (*out_length + 11 >= capacity)
        return;

    char16_t code = 0;
    u16 font = 0;
    getPictFontCodeAndFont_(&code, &font, info->data[0]);
    if (code == 0)
        return;

    char16_t* dst = out + *out_length;

    // The picture font tag is expanded into the tag that selects the picture font followed by a
    // tag that resets it.
    const char16_t header[4] = {cTagEscape, 0, 0x0081, 2};
    memcpy(dst, header, sizeof(header));
    dst[4] = font;
    dst[5] = code;

    dst[6] = cTagEscape;
    dst[7] = 0;
    dst[8] = 0x0081;
    dst[9] = 2;
    dst[10] = 0xffff;
    *out_length += 11;
    *line_count += 1;
}

void TagProcessor::preProcessGrammarTag_(const TagInfo*, char16_t*, u32*, u32*, u32,
                                         const char16_t*, u32, void*) {}

void TagProcessor::preProcessAppTag_(const TagInfo*, char16_t* out, u32* out_length, u32*,
                                     u32 capacity, const char16_t* str, u32 length, void*) {
    if (*out_length + length >= capacity)
        return;

    memcpy(out + *out_length, str, length * 2);
    *out_length += length;
}

f32 TagProcessor::getRubyScale_() const {
    return 0.4f;
}

f32 TagProcessor::getRubyScaleMax_() const {
    return 1.0f;
}

f32 TagProcessor::getRubyBaseLinkOffset_() const {
    return 0.0f;
}

f32 TagProcessor::getRubyCharSpace_() const {
    return 0.0f;
}

f32 TagProcessor::getPictFontScale_() const {
    return 1.0f;
}

void TagProcessor::getPictFontCodeAndFont_(char16_t* code, u16* font, u8) const {
    *code = 0;
    *font = 0;
}

}  // namespace eui
