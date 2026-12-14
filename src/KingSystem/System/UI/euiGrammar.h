#pragma once

#include <basis/seadTypes.h>
#include <prim/seadStringBuilder.h>

namespace eui {

/// Text formatting helpers used by the UI widgets.
class Grammar {
public:
    /// Appends @p value to @p builder, with thousands separators inserted.
    static void formatNumberWithDelimiter(sead::StringBuilderBase<char>* builder,
                                          unsigned long value);
};

}  // namespace eui
