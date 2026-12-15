#include "KingSystem/System/UI/euiTextSearcher.h"

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageSet.h"
#include "KingSystem/System/UI/ui2dTextBox.h"
#include "nn/ui2d/ui2d_Layout.h"

namespace eui {

[[gnu::noinline]] void CreateLayoutItemUniqueName(sead::StringBuilderBase<char>* builder,
                                                  const char* name, const LayoutEx* layout) {
    builder->clear();
    AppendLayoutItemUniqueName(builder, name, layout);
}

// The inlined sead string helpers and the stack layout of the local strings are laid out
// differently from the original compiler's output; the produced name is identical.
// NON_MATCHING: inlined sead string helpers and local string stack layout differ.
[[gnu::noinline]] void CreateLayoutItemUniqueNameByPath(sead::StringBuilderBase<char>* builder,
                                                        const char* path, const LayoutEx* layout) {
    builder->clear();
    if (path[0] == '\0')
        return;

    if (path[0] == '/') {
        builder->copy(path + 1, -1);
        builder->replaceChar('/', '-');
        return;
    }

    sead::SafeStringBase<char> path_str(path);
    sead::FixedSafeString<64> segment;
    sead::SafeStringBase<char>::token_iterator it = path_str.tokenBegin("/");
    it.getAndForward(&segment);
    AppendLayoutItemUniqueName(builder, segment.cstr(), layout);
    while (it != path_str.tokenEnd("/")) {
        builder->append("-", -1);
        it.getAndForward(&segment);
        builder->append(segment.cstr(), -1);
    }
}

// The loop counter and the array addressing are allocated differently from the original; the
// appended string is identical.
// NON_MATCHING: loop counter allocation and indexed-load addressing differ.
[[gnu::noinline]] void AppendLayoutItemUniqueName(sead::StringBuilderBase<char>* builder,
                                                  const char* name, const LayoutEx* layout) {
    if (layout != nullptr && layout->mParentLayout != nullptr) {
        const LayoutEx* layouts[5];
        s32 count = 0;
        for (const LayoutEx* l = layout; l->mParentLayout != nullptr; l = l->mParentLayout) {
            layouts[count++] = l;
            if (count == 5)
                break;
        }

        for (s32 i = count - 1; i >= 0; --i) {
            builder->append(layouts[i]->GetPane()->GetName(), -1);
            builder->append("-", -1);
        }
    }

    builder->append(name, -1);
}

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
