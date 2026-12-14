#pragma once

#include <nn/ui2d/ui2d_Layout.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"

// Declaration for the (not yet decompiled) eui layout type used by the UI code.

namespace sead {
class Heap;
}

namespace agl::utl {
class MultiFilter;
}

namespace eui {

class AnimatorSet;
class Screen;

/// Extended layout, with animation and message helpers.
class LayoutEx : public nn::ui2d::Layout {
public:
    enum class OpenAnim : s32;

    Animator* createAnimatorAuto(const char* name, bool make_active);
    Animator* tryCreateAnimatorAuto(const char* name, bool make_active);
    Animator* tryCreateAnimatorAutoWithWarning(const char* name, bool make_active);
    AnimatorSet* createAnimatorSet(const char* const* names, u32 count, bool make_active);
    LayoutEx* findPartsLayout(const char* name);
    void startAnimOpenImpl_(bool child_also, OpenAnim anim, bool force);

    void startAnimCloseImpl_(bool child_also, bool force);
    bool isAnimCloseEnd(bool child_also) const;
    bool setMessageStringForEachId(const char* id, const MessageString& message, bool recurse,
                                   void* ctx);

    u8 _60[0x68 - 0x60];  // 0x60
    Animator* mAnimator;  // 0x68
    u8 _70[0x80 - 0x70];  // 0x70
    Screen* mScreen;      // 0x80
    /// Layout that contains this one as a parts layout, if any.
    LayoutEx* mParentLayout;  // 0x88
    u8 _90;                   // 0x90
    s8 mAnimState;            // 0x91
};

/// Sets the texture of the given texture info from a material's texture map.
void SetTextureInfoFromTexMap(nn::ui2d::TextureInfo* info, const nn::ui2d::TexMap& tex_map);

/// Creates the multi filter that the given pane's "FrameBufferUse" data describes.
agl::utl::MultiFilter* InitializeMultiFilter(sead::Heap* heap, const nn::ui2d::Pane& pane,
                                             LayoutEx* layout);

}  // namespace eui
