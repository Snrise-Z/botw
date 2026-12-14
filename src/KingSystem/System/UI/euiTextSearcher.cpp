#include "KingSystem/System/UI/euiTextSearcher.h"

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageSet.h"
#include "KingSystem/System/UI/ui2dTextBox.h"
#include "nn/ui2d/ui2d_Layout.h"

namespace eui {

TextSearcher::TextSearcher(const MessageSet* message_set, TagProcessor* tag_processor)
    : mMessageSet(message_set), mTagProcessor(tag_processor) {}

TextSearcher::~TextSearcher() = default;

void TextSearcher::SearchText(nn::ui2d::TextSearcher::TextInfo* info, const char* name,
                              nn::ui2d::Layout* layout, nn::ui2d::TextBox* text_box,
                              [[maybe_unused]] nn::ui2d::Layout* layout2) {
    if (!mMessageSet)
        return;

    sead::FixedStringBuilder<256> builder;
    if (name == nullptr) {
        CreateLayoutItemUniqueName(&builder, text_box->GetName(),
                                   static_cast<const LayoutEx*>(layout));
    } else if (name[0] == '-' || name[0] == '@') {
        // Names starting with these characters are not looked up.
    } else if (name[0] == '=') {
        CreateLayoutItemUniqueNameByPath(&builder, name + 1, static_cast<const LayoutEx*>(layout));
    } else {
        builder.copy(name, -1);
    }

    if (builder.getLength() != 0) {
        MessageString message = mMessageSet->tryFindMessage(builder.cstr());
        if (message.mString) {
            info->mString = message.mString;
            info->mLength = message.mLength;
        }
    }

    if (info->mMessageIndex != -1)
        info->mPage = info->mMessageIndex;
}

}  // namespace eui
