#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/seadDebugMenuSkinBase.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class DebugMenuSkinDefault : public DebugMenuSkinBase {
    SEAD_RTTI_OVERRIDE(DebugMenuSkinDefault, DebugMenuSkinBase)

public:
    DebugMenuSkinDefault();
    ~DebugMenuSkinDefault() override = default;

    void beginDrawImage(DrawInstance* instance, const Viewport* viewport) override;
    void endDrawImage(DrawInstance* instance) override;
    void drawBackground(DrawInstance* instance, const Vector3f& pos, const Vector2f& size) override;
    void drawTitleBackground(DrawInstance* instance, const Vector3f& pos,
                             const Vector2f& size) override;
    void drawItemBackground(DrawInstance* instance, const Vector3f& pos,
                            const Vector2f& size) override;
    void drawScrollBar(DrawInstance* instance, const Vector3f& pos, const Vector2f& size,
                       f32 offset, f32 length) override;
    void drawQuad(DrawInstance* instance, const Vector3f& pos, const Vector2f& size,
                  const Color4f& color0, const Color4f& color1, bool transparent) override;
    void beginDrawText(DrawInstance* instance, const Viewport* viewport) override;
    void endDrawText(DrawInstance* instance) override;
    void drawTitleText(DrawInstance* instance, const Vector3f& pos,
                       const SafeStringBase<char>& text) override;
    void drawItemText(DrawInstance* instance, const Vector3f& pos,
                      const SafeStringBase<char>& text) override;
    void drawCursorText(DrawInstance* instance, const Vector3f& pos) override;
    void drawFolderText(DrawInstance* instance, const Vector3f& pos, bool folder) override;
    void drawText(DrawInstance* instance, const Vector3f& pos, const SafeStringBase<char>& text,
                  const Color4f& color) override;
    f32 getLineHeight() override;
    f32 getFontWidth() override;

private:
    friend class DebugMenu;

    f32 mLineHeight;  // 0x08
    f32 mFontWidth;   // 0x0c
};

}  // namespace sead
