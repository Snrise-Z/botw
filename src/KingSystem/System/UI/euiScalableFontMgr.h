#pragma once

#include <prim/seadSafeString.h>

#include "nn/font/nnFontFontBase.h"

// Partial declaration for the (not yet decompiled) eui scalable font manager. Only the members
// needed by eui::FontMgr are modelled here.

namespace eui {

class ScalableFontMgr {
public:
    /// Returns the scalable font called @a name, or nullptr if there is none.
    /// The original returns nn::font::ScalableFont*, which derives from nn::font::FontBase.
    nn::font::FontBase* getFont(const sead::SafeString& name) const;
};

}  // namespace eui
