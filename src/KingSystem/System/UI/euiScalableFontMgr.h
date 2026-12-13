#pragma once

#include <prim/seadSafeString.h>

#include "nn/font/nnFontFontBase.h"

// Partial declaration for the (not yet decompiled) eui scalable font manager. Only the members
// needed by the decompiled eui code are modelled here.

namespace eui {

class ScalableFontMgr {
public:
    /// Advances the scalable font manager.
    void update();

    /// Returns the scalable font called @a name, or nullptr if there is none.
    /// The original returns nn::font::ScalableFont*, which derives from nn::font::FontBase.
    nn::font::FontBase* getFont(const sead::SafeString& name);
};

}  // namespace eui
