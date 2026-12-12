#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

// Declaration for sead debug menu skin types that are used by the game but are missing from the
// pinned sead submodule. Keep them here until sead gains them upstream.

namespace sead {

class Viewport;
class Color4f;

class DebugMenuSkinBase {
    SEAD_RTTI_BASE(DebugMenuSkinBase)

public:
    class DrawInstance;

    virtual ~DebugMenuSkinBase() = default;

    virtual void beginDrawImage(DrawInstance* instance, const Viewport* viewport) = 0;
    virtual void endDrawImage(DrawInstance* instance) = 0;
    virtual void drawBackground(DrawInstance* instance, const Vector3f& pos,
                                const Vector2f& size) = 0;
    virtual void drawTitleBackground(DrawInstance* instance, const Vector3f& pos,
                                     const Vector2f& size) = 0;
    virtual void drawItemBackground(DrawInstance* instance, const Vector3f& pos,
                                    const Vector2f& size) = 0;
    virtual void drawScrollBar(DrawInstance* instance, const Vector3f& pos, const Vector2f& size,
                               f32 offset, f32 length) = 0;
    virtual void drawQuad(DrawInstance* instance, const Vector3f& pos, const Vector2f& size,
                          const Color4f& color0, const Color4f& color1, bool transparent) = 0;
    virtual void beginDrawText(DrawInstance* instance, const Viewport* viewport) = 0;
    virtual void endDrawText(DrawInstance* instance) = 0;
    virtual void drawTitleText(DrawInstance* instance, const Vector3f& pos,
                               const SafeStringBase<char>& text) = 0;
    virtual void drawItemText(DrawInstance* instance, const Vector3f& pos,
                              const SafeStringBase<char>& text) = 0;
    virtual void drawCursorText(DrawInstance* instance, const Vector3f& pos) = 0;
    virtual void drawFolderText(DrawInstance* instance, const Vector3f& pos, bool folder) = 0;
    virtual void drawText(DrawInstance* instance, const Vector3f& pos,
                          const SafeStringBase<char>& text, const Color4f& color) = 0;
    virtual f32 getLineHeight() = 0;
    virtual f32 getFontWidth() = 0;
};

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
    f32 mLineHeight;  // 0x08
    f32 mFontWidth;   // 0x0c
};

}  // namespace sead
