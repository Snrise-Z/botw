#pragma once

#include <basis/seadTypes.h>
#include <prim/seadStringBuilder.h>
#include "KingSystem/Utils/Types.h"
#include "nn/ui2d/ui2d_TextSearcher.h"

namespace eui {

class LayoutEx;
class MessageSet;
class TagProcessor;

/// Appends the name of the layout item that the text box belongs to to the builder.
[[gnu::noinline]] void CreateLayoutItemUniqueName(sead::StringBuilderBase<char>* builder,
                                                  const char* name, const LayoutEx* layout);
/// Appends the unique name of a single layout item, without clearing the builder first.
[[gnu::noinline]] void AppendLayoutItemUniqueName(sead::StringBuilderBase<char>* builder,
                                                  const char* name, const LayoutEx* layout);
/// Appends the unique name of the layout item referenced by a '=' path to the builder.
[[gnu::noinline]] void CreateLayoutItemUniqueNameByPath(sead::StringBuilderBase<char>* builder,
                                                        const char* path, const LayoutEx* layout);

/// Looks up messages for text boxes of a layout.
class TextSearcher : public nn::ui2d::TextSearcher {
public:
    TextSearcher(const MessageSet* message_set, TagProcessor* tag_processor);
    ~TextSearcher() override;

    void SearchText(nn::ui2d::TextSearcher::TextInfo* info, const char* name,
                    nn::ui2d::Layout* layout, nn::ui2d::TextBox* text_box,
                    nn::ui2d::Layout* layout2) override;

    TagProcessor* getTagProcessor() const { return mTagProcessor; }

protected:
    const MessageSet* mMessageSet;  // 0x08
    TagProcessor* mTagProcessor;    // 0x10
};
KSYS_CHECK_SIZE_NX150(TextSearcher, 0x18);

}  // namespace eui
