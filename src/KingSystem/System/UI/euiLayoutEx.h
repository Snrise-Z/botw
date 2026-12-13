#pragma once

#include <nn/ui2d/ui2d_Layout.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"

// Declaration for the (not yet decompiled) eui layout type used by the UI code.

namespace eui {

/// Extended layout, with animation and message helpers.
class LayoutEx : public nn::ui2d::Layout {
public:
    Animator* createAnimatorAuto(const char* name, bool make_active);
    Animator* tryCreateAnimatorAuto(const char* name, bool make_active);
    LayoutEx* findPartsLayout(const char* name);
    void startAnimCloseImpl_(bool child_also, bool force);
    bool isAnimCloseEnd(bool child_also) const;
    bool setMessageStringForEachId(const char* id, const MessageString& message, bool recurse,
                                   void* ctx);
};

/// Sets the texture of the given texture info from a material's texture map.
void SetTextureInfoFromTexMap(nn::ui2d::TextureInfo* info, const nn::ui2d::TexMap& tex_map);

}  // namespace eui
